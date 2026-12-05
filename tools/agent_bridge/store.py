"""Durable, provider-independent debug feedback mailbox. Not a game authority."""
import base64
import hashlib
import hmac
import json
import re
import secrets
import sqlite3
import time
from contextlib import contextmanager

MAX_IMAGE = 8 * 1024 * 1024
MAX_PATCH = 16 * 1024 * 1024
MAX_CONTEXT = 128 * 1024
MAX_FEEDBACK = 128
MAX_PATCHES = 128
MAX_SESSIONS = 128
MAX_SESSION_BYTES = 64 * 1024 * 1024
MAX_TOTAL_BYTES = 512 * 1024 * 1024
PATCH_KINDS = {"PresentationSettings", "Material", "Texture", "ShaderGraph",
               "Animation", "Effect", "Ui"}


class BridgeError(ValueError):
    pass


def require(condition, message):
    if not condition:
        raise BridgeError(message)


def hex_id(value, size):
    return isinstance(value, str) and re.fullmatch(r"[0-9a-f]{%d}" % size, value) is not None


def number(value):
    return type(value) is int and 0 <= value <= 2**63 - 1


def target_id(value):
    return (isinstance(value, str) and re.fullmatch(r"[A-Za-z0-9_:\-][A-Za-z0-9_.:\-]{0,191}", value)
            and ".." not in value and not value.endswith("."))


def decode(value, limit):
    require(isinstance(value, str) and len(value) <= ((limit + 2) // 3) * 4, "payload too large")
    try:
        result = base64.b64decode(value, validate=True)
    except (ValueError, TypeError):
        raise BridgeError("invalid base64") from None
    require(0 < len(result) <= limit, "invalid payload size")
    return result


def png(value):
    result = decode(value, MAX_IMAGE)
    require(result[:8] == b"\x89PNG\r\n\x1a\n" and len(result) >= 33
            and result[8:16] == b"\x00\x00\x00\x0dIHDR", "not a PNG header")
    w = int.from_bytes(result[16:20], "big")
    h = int.from_bytes(result[20:24], "big")
    require(0 < w <= 4096 and 0 < h <= 4096 and w*h <= 8388608, "invalid image extent")
    # Opaque bytes; full PNG decoding/validation is the recipient's responsibility.
    return result


def digest(value):
    return hashlib.sha256(value).hexdigest()


def proposal_auth_message(feedback_id, envelope, expires):
    """Canonical ASCII fields. Device bearer is a session-scoped MAC key."""
    s = envelope["scope"]
    return "\n".join(("AIVERSE-BRIDGE-PROPOSAL-1", feedback_id, s["buildSha"],
                      s["projectHash"], s["sessionId"], str(s["runtimeEpoch"]),
                      envelope["patchId"], envelope["payloadSha256"],
                      str(envelope["baseRevision"]), str(envelope["tick"]),
                      envelope["kind"], envelope["target"], str(expires))).encode("ascii")


def encode(value):
    return base64.b64encode(value).decode("ascii")


class Store:
    def __init__(self, path):
        self.path = str(path)
        with self.transaction() as db:
            db.executescript("""
                CREATE TABLE IF NOT EXISTS bridge_sessions(
                    id TEXT PRIMARY KEY, build TEXT NOT NULL, project TEXT NOT NULL,
                    expires INTEGER NOT NULL, revoked INTEGER NOT NULL DEFAULT 0);
                CREATE TABLE IF NOT EXISTS bridge_tokens(
                    hash TEXT PRIMARY KEY, session TEXT NOT NULL REFERENCES bridge_sessions(id),
                    role TEXT NOT NULL CHECK(role IN ('agent','device')));
                CREATE TABLE IF NOT EXISTS bridge_bound_device(
                    session TEXT PRIMARY KEY REFERENCES bridge_sessions(id));
                CREATE TABLE IF NOT EXISTS bridge_pairing(
                    hash TEXT PRIMARY KEY, session TEXT NOT NULL UNIQUE REFERENCES bridge_sessions(id),
                    expires INTEGER NOT NULL);
                CREATE TABLE IF NOT EXISTS bridge_feedback(
                    session TEXT NOT NULL REFERENCES bridge_sessions(id), id TEXT NOT NULL,
                    epoch INTEGER NOT NULL, serial INTEGER NOT NULL, tick INTEGER NOT NULL,
                    revision INTEGER NOT NULL, task TEXT NOT NULL, original BLOB NOT NULL,
                    marked BLOB NOT NULL, content_hash TEXT NOT NULL, created INTEGER NOT NULL,
                    PRIMARY KEY(session,id));
                CREATE TABLE IF NOT EXISTS bridge_patches(
                    session TEXT NOT NULL, id TEXT NOT NULL, feedback TEXT NOT NULL,
                    envelope TEXT NOT NULL, payload BLOB NOT NULL, created INTEGER NOT NULL,
                    status TEXT NOT NULL DEFAULT 'queued', receipt TEXT NOT NULL DEFAULT '',
                    PRIMARY KEY(session,id),
                    FOREIGN KEY(session,feedback) REFERENCES bridge_feedback(session,id));
            """)

    @contextmanager
    def transaction(self):
        db = sqlite3.connect(self.path, timeout=10)
        db.row_factory = sqlite3.Row
        db.execute("PRAGMA foreign_keys=ON")
        try:
            db.execute("BEGIN IMMEDIATE")
            yield db
            db.commit()
        except BaseException:
            db.rollback()
            raise
        finally:
            db.close()

    def create_session(self, build, project, ttl=3600):
        """Operator-only, never registered as an MCP tool."""
        require(hex_id(build, 40) and hex_id(project, 64), "invalid build/project identity")
        require(number(ttl) and 60 <= ttl <= 86400, "invalid session lifetime")
        sid, agent, device = secrets.token_hex(16), secrets.token_hex(32), secrets.token_hex(32)
        expires = int(time.time()) + ttl
        with self.transaction() as db:
            require(db.execute("SELECT COUNT(*) FROM bridge_sessions").fetchone()[0] < MAX_SESSIONS,
                    "session capacity reached; operator must purge old sessions")
            db.execute("INSERT INTO bridge_sessions VALUES(?,?,?,?,0)", (sid, build, project, expires))
            db.executemany("INSERT INTO bridge_tokens VALUES(?,?,?)",
                           [(digest(t.encode()), sid, r) for t, r in [(agent,"agent"),(device,"device")]])
        return {"session":sid, "agent_token":agent, "device_token":device, "expires":expires}

    def create_pairing(self, token):
        """Agent grants a short-lived single-use device pairing capability."""
        code = secrets.token_hex(16)
        with self.transaction() as db:
            scope = self._scope(db, token, "agent")
            sid = scope["id"]
            require(db.execute("SELECT 1 FROM bridge_bound_device WHERE session=?",(sid,)).fetchone() is None,
                    "device already paired; create a fresh session")
            require(db.execute("SELECT 1 FROM bridge_feedback WHERE session=?",(sid,)).fetchone() is None,
                    "session already used; create a fresh session")
            expires = min(scope["expires"], int(time.time()) + 300)
            db.execute("DELETE FROM bridge_pairing WHERE session=?", (sid,))
            db.execute("INSERT INTO bridge_pairing VALUES(?,?,?)",
                       (digest(code.encode()), sid, expires))
            return {"code":code,"expires":expires,"session":sid}

    def redeem_pairing(self, code, build, project):
        require(hex_id(code,32) and hex_id(build,40) and hex_id(project,64),"pairing refused")
        token = secrets.token_hex(32)
        with self.transaction() as db:
            row = db.execute("""SELECT s.*, p.expires AS pairing_expires FROM bridge_pairing p
                JOIN bridge_sessions s ON s.id=p.session WHERE p.hash=?""",
                (digest(code.encode()),)).fetchone()
            now = int(time.time())
            require(row is not None and not row["revoked"] and row["expires"]>now
                    and row["pairing_expires"]>now and row["build"]==build
                    and row["project"]==project,"pairing refused")
            sid=row["id"]
            require(db.execute("SELECT 1 FROM bridge_bound_device WHERE session=?",(sid,)).fetchone() is None,
                    "pairing refused")
            require(db.execute("SELECT 1 FROM bridge_feedback WHERE session=?",(sid,)).fetchone() is None,
                    "pairing refused")
            db.execute("INSERT INTO bridge_bound_device VALUES(?)",(sid,))
            # Exactly one current device credential per development session.
            db.execute("DELETE FROM bridge_tokens WHERE session=? AND role='device'",(sid,))
            db.execute("INSERT INTO bridge_tokens VALUES(?,?,?)",(digest(token.encode()),sid,"device"))
            db.execute("DELETE FROM bridge_pairing WHERE session=?",(sid,))
            return {"session":sid,"device_token":token,"expires":row["expires"],
                    "build":build,"project":project}

    def revoke(self, sid):
        with self.transaction() as db:
            db.execute("UPDATE bridge_sessions SET revoked=1 WHERE id=?", (sid,))

    def purge_expired(self):
        """Operator-only deletion. Expiry never extends from activity."""
        with self.transaction() as db:
            ids = [r[0] for r in db.execute(
                "SELECT id FROM bridge_sessions WHERE revoked=1 OR expires<=?",(int(time.time()),))]
            for sid in ids:
                for table in ("bridge_patches","bridge_feedback","bridge_tokens","bridge_pairing","bridge_bound_device"):
                    db.execute("DELETE FROM "+table+" WHERE session=?",(sid,))
                db.execute("DELETE FROM bridge_sessions WHERE id=?",(sid,))
            return len(ids)

    def _check_bytes(self, db, sid, extra):
        for session,limit in ((sid,MAX_SESSION_BYTES),(None,MAX_TOTAL_BYTES)):
            where,args = (" WHERE session=?",(session,)) if session else ("",())
            feedback = db.execute("SELECT COALESCE(SUM(length(original)+length(marked)+length(CAST(task AS BLOB))),0) FROM bridge_feedback"+where,args).fetchone()[0]
            patches = db.execute("SELECT COALESCE(SUM(length(payload)+length(envelope)+length(CAST(receipt AS BLOB))),0) FROM bridge_patches"+where,args).fetchone()[0]
            require(feedback+patches+extra<=limit,"mailbox storage quota reached")

    def _scope(self, db, token, role=None):
        require(hex_id(token, 64), "unauthorized")
        row = db.execute("""SELECT s.*, t.role FROM bridge_tokens t
            JOIN bridge_sessions s ON s.id=t.session WHERE t.hash=?""", (digest(token.encode()),)).fetchone()
        require(row is not None and not row["revoked"] and row["expires"] > int(time.time())
                and (role is None or row["role"] == role), "unauthorized")
        return row

    def identity(self, token):
        with self.transaction() as db:
            r = self._scope(db, token)
            return {k:r[k] for k in ("id","build","project","expires","role")}

    def submit_feedback(self, token, feedback_id, epoch, serial, tick, revision, task, original, marked):
        require(hex_id(feedback_id,32) and all(number(v) for v in (epoch,serial,tick,revision))
                and epoch > 0 and serial > 0, "invalid frame identity")
        require(isinstance(task,str) and 0 < len(task.encode("utf-8")) <= MAX_CONTEXT, "invalid task")
        clean, annotated = png(original), png(marked)
        require(clean[16:24]==annotated[16:24],"image dimensions differ")
        meta = json.dumps([epoch,serial,tick,revision,task,digest(clean),digest(annotated)],
                          ensure_ascii=False,separators=(",",":"))
        fingerprint = digest(meta.encode())
        with self.transaction() as db:
            sid = self._scope(db,token,"device")["id"]
            prior = db.execute("SELECT content_hash FROM bridge_feedback WHERE session=? AND id=?",
                               (sid,feedback_id)).fetchone()
            if prior:
                require(prior[0] == fingerprint, "feedback ID conflict")
                return {"feedback_id":feedback_id,"duplicate":True}
            require(db.execute("SELECT COUNT(*) FROM bridge_feedback WHERE session=?",(sid,)).fetchone()[0]
                    < MAX_FEEDBACK, "feedback capacity reached")
            self._check_bytes(db,sid,len(clean)+len(annotated)+len(task.encode("utf-8")))
            db.execute("INSERT INTO bridge_feedback VALUES(?,?,?,?,?,?,?,?,?,?,?)",
                       (sid,feedback_id,epoch,serial,tick,revision,task,clean,annotated,fingerprint,int(time.time())))
            return {"feedback_id":feedback_id,"duplicate":False}

    def list_feedback(self, token):
        with self.transaction() as db:
            sid = self._scope(db,token,"agent")["id"]
            rows = db.execute("""SELECT id,epoch,serial,tick,revision,created FROM bridge_feedback
                WHERE session=? ORDER BY created,id""",(sid,))
            return [dict(row) for row in rows]

    def get_feedback(self, token, feedback_id, image=None):
        require(image in (None,"original","marked"),"invalid image selector")
        with self.transaction() as db:
            sid = self._scope(db,token,"agent")["id"]
            col = image or "id,epoch,serial,tick,revision,task,created"
            row = db.execute("SELECT "+col+" FROM bridge_feedback WHERE session=? AND id=?",
                             (sid,feedback_id)).fetchone()
            require(row is not None,"feedback not found")
            return row[0] if image else dict(row)

    def propose_patch(self, token, feedback_id, patch_id, kind, target, payload):
        require(hex_id(patch_id,32) and kind in PATCH_KINDS and target_id(target),"unsupported patch")
        data = decode(payload,MAX_PATCH)
        with self.transaction() as db:
            scope = self._scope(db,token,"agent")
            sid = scope["id"]
            fb = db.execute("SELECT epoch,tick,revision FROM bridge_feedback WHERE session=? AND id=?",
                            (sid,feedback_id)).fetchone()
            require(fb is not None,"feedback not found")
            envelope = {"scope":{"buildSha":scope["build"],"projectHash":scope["project"],
                                 "sessionId":sid,"runtimeEpoch":fb["epoch"]},
                        "patchId":patch_id,"payloadSha256":digest(data),"baseRevision":fb["revision"],
                        "tick":fb["tick"],"kind":kind,"target":target}
            encoded = json.dumps(envelope,sort_keys=True,separators=(",",":"))
            prior = db.execute("SELECT envelope,feedback,status FROM bridge_patches WHERE session=? AND id=?",
                               (sid,patch_id)).fetchone()
            if prior:
                require(prior["envelope"]==encoded and prior["feedback"]==feedback_id,"patch ID conflict")
                return {"patch_id":patch_id,"status":prior["status"]}
            require(db.execute("SELECT COUNT(*) FROM bridge_patches WHERE session=?",(sid,)).fetchone()[0]
                    < MAX_PATCHES,"patch capacity reached")
            self._check_bytes(db,sid,len(data)+len(encoded))
            db.execute("""INSERT INTO bridge_patches(session,id,feedback,envelope,payload,created)
                       VALUES(?,?,?,?,?,?)""",(sid,patch_id,feedback_id,encoded,data,int(time.time())))
            return {"patch_id":patch_id,"status":"queued"}

    def list_patches(self, token):
        with self.transaction() as db:
            sid = self._scope(db,token)["id"]
            return [dict(r) for r in db.execute("""SELECT id,feedback,created,status,receipt
                FROM bridge_patches WHERE session=? ORDER BY created,id""",(sid,))]

    def get_patch(self, token, patch_id):
        with self.transaction() as db:
            scope = self._scope(db,token,"device")
            sid = scope["id"]
            row = db.execute("SELECT envelope,payload,status,feedback FROM bridge_patches WHERE session=? AND id=?",
                             (sid,patch_id)).fetchone()
            require(row is not None and row["status"]=="queued","patch not queued")
            envelope=json.loads(row["envelope"])
            expires=min(scope["expires"],int(time.time())+120)
            mac=hmac.new(token.encode("ascii"),proposal_auth_message(row["feedback"],envelope,expires),hashlib.sha256).hexdigest()
            return {"feedback_id":row["feedback"],"envelope":envelope,"payload":encode(row["payload"]),
                    "expires":expires,"mac":mac,"status":"proposal_only","requires_local_approval":True}

    def report_patch(self, token, patch_id, status, receipt):
        require(status in ("accepted","rejected","rolled_back","failed") and isinstance(receipt,str)
                and len(receipt.encode("utf-8"))<=8192,"invalid receipt")
        with self.transaction() as db:
            sid = self._scope(db,token,"device")["id"]
            row = db.execute("SELECT status,receipt FROM bridge_patches WHERE session=? AND id=?",
                             (sid,patch_id)).fetchone()
            require(row is not None,"patch not found")
            if row["status"]!="queued":
                require(row["status"]==status and row["receipt"]==receipt,"terminal receipt conflict")
            else:
                self._check_bytes(db,sid,len(receipt.encode("utf-8")))
                db.execute("UPDATE bridge_patches SET status=?,receipt=? WHERE session=? AND id=?",
                           (status,receipt,sid,patch_id))
            return {"patch_id":patch_id,"status":status,"source":"device_reported"}
