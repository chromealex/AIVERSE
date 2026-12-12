#!/usr/bin/env python3
"""Online backend end to end: the reference server (tools/online/server.py) with the meta service, a real battle server
(aiverse_server --battle-port --control-port) behind its matchmaker, and the C++ client (aiverse_online_tests).
Also checks the server's HTTP surface directly: config validation, body limits, auth throttle, battle report collection
through a signed control channel, and authority-only endpoints.

Usage: online_backend_test.py --client aiverse_online_tests --battle aiverse_battle --server aiverse_server --meta aiverse_meta_service
"""
import argparse
import base64
import hashlib
import json
import os
import socket
import subprocess
import sys
import tempfile
import threading
import time
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/online'))
import server as online  # noqa: E402  (tools/online/server.py)


def free_port(kind=socket.SOCK_STREAM):
    with socket.socket(socket.AF_INET, kind) as s:
        s.bind(('127.0.0.1', 0))
        return s.getsockname()[1]


def http(url, method='GET', body=None, token=None, raw=None, ctype='application/json'):
    data = raw if raw is not None else (json.dumps(body).encode() if body is not None else None)
    req = urllib.request.Request(url, data=data, method=method)
    if data is not None:
        req.add_header('Content-Type', ctype)
    if token:
        req.add_header('Authorization', 'Bearer ' + token)
    try:
        with urllib.request.urlopen(req, timeout=20) as r:
            return r.status, json.loads(r.read() or b'{}')
    except urllib.error.HTTPError as e:
        return e.code, json.loads(e.read() or b'{}')


def wait_port(port, proc, what):
    for _ in range(400):
        if proc.poll() is not None:
            raise SystemExit('%s exited early: %s' % (what, proc.stdout.read() if proc.stdout else ''))
        try:
            with socket.create_connection(('127.0.0.1', port), timeout=0.2):
                return
        except OSError:
            time.sleep(0.05)
    raise SystemExit('%s did not listen on %d' % (what, port))


def check(cond, what):
    if not cond:
        raise SystemExit('FAIL: ' + what)


def config_checks():
    online.parse_config({'schema': 1, 'queues': [{'id': 'q', 'mode': 'lockstep'}]})
    for bad in ({'schema': 2}, {'nope': 1}, {'queues': [{'id': 'q', 'mode': 'peer'}]},
                {'queues': [{'id': 'q', 'board': 'missing'}]}, {'queues': [{'id': 'q', 'teams': 0}]},
                {'saves': {'maxBytes': 1 << 30}}, {'queues': [{'id': 'q'}, {'id': 'q'}]}):
        try:
            online.parse_config(bad)
        except online.ConfigError:
            continue
        raise SystemExit('FAIL: config accepted %r' % bad)
    r = {'a': 1500.0, 'b': 1500.0}
    new = online.elo_teams(r, {'a': 1, 'b': 2}, 1)
    check(round(new['a']) == 1516 and round(new['b']) == 1484, 'elo 1v1')
    new = online.elo_teams(r, {'a': 1, 'b': 2}, -1)
    check(new == r, 'elo draw between equals')
    check(online.check_password('pass word 1', online.hash_password('pass word 1')) and
          not online.check_password('pass word 2', online.hash_password('pass word 1')), 'scrypt')


class FakeControl(threading.Thread):
    """A battle server control port that answers "reports" with one finished match (signed like BattleControl.cpp)."""
    def __init__(self, key, reports):
        super().__init__(daemon=True)
        self.key, self.reports = key, reports
        self.sock = socket.socket()
        self.sock.bind(('127.0.0.1', 0))
        self.sock.listen(4)
        self.port = self.sock.getsockname()[1]
        self.seen = []

    def run(self):
        while True:
            conn, _ = self.sock.accept()
            with conn:
                line = b''
                while b'\n' not in line:
                    line += conn.recv(65536)
                text = line.split(b'\n')[0].decode()
                body = text[65:]
                ok = hashlib.blake2b(body.encode(), key=self.key, digest_size=32).hexdigest() == text[:64]
                req = json.loads(body)
                self.seen.append((ok, req['op']))
                reply = {'ok': ok, 'op': req['op'], 'nonce': req['nonce'], 'ts': str(int(time.time() * 1000))}
                if req['op'] == 'reports':
                    reply['reports'], self.reports = self.reports, []
                answer = json.dumps(reply)
                mac = hashlib.blake2b(answer.encode(), key=self.key, digest_size=32).hexdigest()
                conn.sendall((mac + ' ' + answer + '\n').encode())


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--client', required=True)
    p.add_argument('--battle', required=True)
    p.add_argument('--server', required=True)
    p.add_argument('--meta', required=True)
    a = p.parse_args()
    config_checks()
    procs = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        for name in ('server.key', 'control.key'):
            (tmp / name).write_text(subprocess.run([a.battle, 'keygen'], capture_output=True, text=True, check=True).stdout)
            os.chmod(tmp / name, 0o600)
        battle_port, control_port, http_port = free_port(socket.SOCK_DGRAM), free_port(), free_port()
        meta_cfg = tmp / 'service.json'
        meta_cfg.write_text(json.dumps({'version': 1, 'economy': {}, 'boards': {'rating': {'update': 'latest'}, 'arcade': {'update': 'best'}}}))
        cfg = {
            'schema': 1, 'game': 'org.aiverse.online-test',
            'saves': {'slots': 4, 'maxBytes': 65536},
            'leaderboards': {'rating': {}, 'arcade': {'clientScores': True}},
            'queues': [{'id': 'duel', 'mode': 'lockstep', 'teams': 2, 'teamSize': 1, 'board': 'rating',
                        'servers': [{'address': '127.0.0.1:%d' % battle_port, 'control': '127.0.0.1:%d' % control_port}],
                        'allocate': {'gameId': 'org.aiverse.online-test', 'mapId': 'duel', 'tickRate': 20, 'joinTimeoutMs': 30000,
                                     'map': {'file': 'maps/duel.json', 'dataHash': '1f', 'slotTeams': [1, 2]}}}],
        }
        (tmp / 'online.json').write_text(json.dumps(cfg))
        (tmp / 'player').mkdir()
        db = tmp / 'online.sqlite'
        tool = [sys.executable, str(ROOT / 'tools/online/server.py'), '--db', str(db)]
        subprocess.run(tool + ['init', '--config', str(tmp / 'online.json')], check=True, capture_output=True)
        authority = subprocess.run(tool + ['authority', 'test-battle'], check=True, capture_output=True, text=True).stdout.strip()
        try:
            bs = subprocess.Popen([a.server, '--udp-port', '0', '--ws-port', '0', '--hosted-only', '--loopback', '--quiet',
                                   '--battle-port', str(battle_port), '--server-key-file', str(tmp / 'server.key'),
                                   '--control-port', str(control_port), '--control-key-file', str(tmp / 'control.key'),
                                   '--max-matches', '4', '--public-address', '127.0.0.1:%d' % battle_port],
                                  stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            procs.append(bs)
            wait_port(control_port, bs, 'aiverse_server')
            srv = subprocess.Popen(tool + ['serve', '--config', str(tmp / 'online.json'), '--port', str(http_port),
                                           '--meta-binary', a.meta, '--meta-config', str(meta_cfg),
                                           '--battle-tool', a.battle, '--server-key-file', str(tmp / 'server.key'),
                                           '--control-key-file', str(tmp / 'control.key')],
                                   stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
            procs.append(srv)
            wait_port(http_port, srv, 'online server')
            url = 'http://127.0.0.1:%d' % http_port

            # HTTP surface
            st, health = http(url + '/v1/health')
            check(st == 200 and health['leaderboards'] and health['battles'], 'health %r' % health)
            st, pub = http(url + '/v1/config')
            check(st == 200 and pub['queues'][0] == {'id': 'duel', 'mode': 'lockstep', 'teams': 2, 'teamSize': 1} and
                  'servers' not in json.dumps(pub), 'public config hides servers')
            check(http(url + '/v1/saves')[0] == 401, 'saves need a session')
            check(http(url + '/v1/auth/guest', 'POST', raw=b'not json')[0] == 400, 'invalid JSON')
            check(http(url + '/v1/auth/guest', 'POST', raw=b'{}', ctype='text/plain')[0] == 415, 'content type')
            st, g = http(url + '/v1/auth/guest', 'POST', {'device': 'x' * 32})
            check(st == 200 and g['guest'], 'guest')
            big = base64.b64encode(b'z' * 70000).decode()
            st, e = http(url + '/v1/saves/a', 'PUT', {'data': big, 'numericMode': 'float'}, g['token'])
            check(st == 413 and e['code'] == 'too_large', 'save size limit')
            st, e = http(url + '/v1/saves/a', 'PUT', {'data': 'AAAA', 'numericMode': 'fixed'}, g['token'])
            check(st == 400, 'numeric mode must be named')
            check(http(url + '/v1/saves/..%2f..', 'GET', token=g['token'])[0] in (400, 404), 'slot names')
            for i in range(4):
                check(http(url + '/v1/saves/s%d' % i, 'PUT', {'data': 'AAAA', 'numericMode': 'float'}, g['token'])[0] == 200, 'slot %d' % i)
            st, e = http(url + '/v1/saves/s9', 'PUT', {'data': 'AAAA', 'numericMode': 'float'}, g['token'])
            check(st == 409 and e['code'] == 'slots_full', 'slot count')
            check(http(url + '/v1/match/1/result', 'POST', {'winner': 1}, g['token'])[0] == 403, 'results need authority')
            check(http(url + '/v1/leaderboards/arcade/scores', 'POST', {'score': 1, 'operation': 'x', 'account': g['account']}, authority)[0] == 200,
                  'authority score')
            st, r = http(url + '/v1/auth/register', 'POST', {'name': 'throttle-me', 'password': 'long enough 1'})
            check(st == 200, 'register')
            check(http(url + '/v1/auth/register', 'POST', {'name': 'THROTTLE-me', 'password': 'long enough 1'})[0] == 409, 'names are case-insensitive')
            codes = [http(url + '/v1/auth/login', 'POST', {'name': 'throttle-me', 'password': 'wrong one %d' % i})[0] for i in range(6)]
            check(codes == [401] * 5 + [429], 'login throttle %r' % codes)
            st, rpc = http(url + '/rpc', 'POST', {'service': 'meta', 'action': 'view', 'operation': '', 'arguments': {}}, g['token'])
            check(st == 200 and rpc.get('code') == 0 and 'state' not in rpc, '/rpc through the online session')

            # C++ client end to end (accounts, saves, real battle allocation + tickets, results, leaderboard, meta)
            out = subprocess.run([a.client, '--url', url, '--authority', authority, '--server-key-file', str(tmp / 'server.key'),
                                  '--queue', 'duel', '--storage', str(tmp / 'player')], capture_output=True, text=True, timeout=180)
            sys.stdout.write(out.stdout)
            sys.stderr.write(out.stderr)
            check(out.returncode == 0, 'C++ client end to end')
            # The battle server holds the allocated match (signed control channel accepted the online server's request).
            key = bytes.fromhex((tmp / 'control.key').read_text().strip())
            status = online.control_call(key, '127.0.0.1:%d' % control_port, {'op': 'status'})
            check(status.get('ok') and any(m.get('expected') == 2 for m in status.get('matches', [])), 'battle server allocation %r' % status)
        finally:
            for pr in procs:
                pr.terminate()
                try:
                    pr.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    pr.kill()

        # Battle reports -> ratings, through a signed control channel (in process, a fake control port with one report).
        db2 = online.database(tmp / 'reports.sqlite')
        fake = FakeControl(bytes.fromhex((tmp / 'control.key').read_text().strip()), [])
        fake.start()
        cfg['queues'][0]['servers'] = [{'address': '127.0.0.1:1', 'control': '127.0.0.1:%d' % fake.port}]
        svc = online.Online(db2, online.parse_config(cfg), None, a.battle, tmp / 'server.key', bytes.fromhex((tmp / 'control.key').read_text().strip()))
        tokens = [svc.guest({'device': 'd%031d' % i}, None)[1] for i in range(2)]
        compat = '1.0|protocol:3|map:duel'
        reqs = [svc.queue_join({'queue': 'duel', 'compatibilityKey': compat}, t['token'])[1] for t in tokens]
        check(reqs[1]['state'] == 'matched' and fake.seen == [(True, 'allocate')], 'fake allocate %r' % fake.seen)
        match = reqs[1]['match']
        fake.reports = [{'matchId': match, 'result': 2, 'consensus': True, 'desync': False, 'aborted': False, 'players': []}]
        svc.collect_reports()
        team2 = [t['account'] for t, r in zip(tokens, [svc.request_state(t['account'], q['request'])[1] for t, q in zip(tokens, reqs)]) if r['team'] == 2][0]
        check(round(svc.rating('duel', team2)[0]) == 1516, 'report rated the match')
        svc.collect_reports()   # nothing new, the match is rated once
        check(svc.rating('duel', team2)[1] == 1, 'rated once')
        # A desynced report voids the match instead of rating it.
        reqs = [svc.queue_join({'queue': 'duel', 'compatibilityKey': compat}, t['token'])[1] for t in tokens]
        fake.reports = [{'matchId': reqs[1]['match'], 'result': 1, 'consensus': True, 'desync': True, 'aborted': False}]
        svc.collect_reports()
        check(db2.execute('SELECT state FROM matches WHERE id=?', (reqs[1]['match'],)).fetchone()[0] == 'void', 'desync voids')
    print('online_backend: ok')


if __name__ == '__main__':
    main()
