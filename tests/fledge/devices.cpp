// Devices: profiles of makers and gateways, uploads, adverts and rooms on
// examples, on spoilt ones and on random input. The digests are those of the
// C++ before the move.
#include "Spoilt.h"
#include "nemilib/devices/DeviceLink.h"
using namespace nemi;
using namespace nemi::lib::devices;
namespace nemi::lib::devices {
using What = Kind;
}
using namespace spoilt;
namespace {
const char kFiles[] =
#include "devices_files.inc"
    ;
Files files;
std::string
advert(Rng &r) { // one of the known ones, often with a byte changed, or cut off
  const size_t n = words.size();
  std::string s = words[n - 1 - r.below(9)];
  for (size_t k = r.below(4); k > 0; --k)
    s[r.below(s.size())] = "0123456789abcdef"[r.below(16)];
  if (r.one(5))
    s.resize(r.below(s.size() + 1) / 2 * 2);
  return s;
}
void tell(told::Told &t, const std::vector<Value> &all) {
  t.n(int64_t(all.size()));
  for (auto &v : all)
    t.n(int64_t(v.kind)), t.n(v.value);
}
void tell(told::Told &t, const Reading &r) {
  t(r.device), t(r.address), t(r.receiver), t(r.format), t(r.profile),
      t(r.rssi), t(r.timeMs), tell(t, r.values);
}
ProfileSet shipped() {
  ProfileSet set;
  for (auto &x : files["frame"])
    set.load(x);
  for (auto &x : files["envelope"])
    set.load(x);
  return set;
}
void frame(const Json &j, told::Told &t) {
  ProfileSet set;
  set.load(j);
  if (set.frames().empty())
    return;
  const auto &p = set.frames()[0];
  t(p.id), t(p.vendor), t(p.model), t(p.key);
  for (auto &f : p.fields)
    t(f.kind), t(f.offset), t(f.size), t(f.isSigned), t(f.bigEndian), t(f.mask),
        t(f.shift), t(f.scale), t(f.divisor), t(f.bias), t(f.skipZero);
  for (size_t k = 0; k < 9; ++k)
    tell(t, set.decode({"0a",
                        "g",
                        -5,
                        7,
                        *fromHex(words[words.size() - 1 - k]),
                        "",
                        "",
                        {}}));
}
void envelope(const Json &j, told::Told &t) {
  const auto p = EnvelopeProfile::parse(j);
  for (auto *s : {&p.id, &p.vendor, &p.model, &p.items, &p.address, &p.rssi,
                  &p.advertisement, &p.time, &p.timeUnit, &p.receiver,
                  &p.batchReceiver, &p.type, &p.device})
    t(*s);
  t(p.keyedByAddress), t(p.valuePaths.size());
  for (auto &[kind, path] : p.valuePaths)
    t(kind), t(path);
  for (auto &x : files["upload"]) {
    int bad = 0;
    for (auto &s : p.read(x["body"], "sender", 99, &bad))
      t(s.address), t(s.receiver), t(s.rssi), t(s.timeMs), t(s.advertisement),
          t(s.type), t(s.identity), tell(t, s.values);
    t(bad);
  }
}
void upload(const Json &j, told::Told &t) {
  static const ProfileSet set = shipped();
  int bad = 0;
  for (auto &r :
       set.ingest(j.getStr("envelope"), j["body"], "sender", 1234, &bad))
    tell(t, r);
  t(bad);
}
// ---- Random input: one step gives one digest.
void adverts(Rng &r, told::Told &t) {
  static const ProfileSet set = shipped();
  const auto text = advert(r);
  const auto bytes = *fromHex(text);
  for (auto &a : parseAd(bytes))
    t(a.type), t(std::string(a.data));
  const auto f = decodeStandard(bytes);
  t(f.has_value());
  if (f)
    t(f->format), t(f->identity), tell(t, f->values);
  if (const auto h = heartRateMeasurement(Bytes(
          bytes.begin(),
          bytes.begin() + long(std::min<size_t>(bytes.size(), r.below(5))))))
    t(h->value);
  tell(t, set.decode({"0a",
                      "g",
                      -5,
                      7,
                      bytes,
                      "",
                      r.one(9) ? "me" : "",
                      {{What::Fall, 3}}}));
}
void texts(Rng &r, told::Told &t) {
  std::string s =
      r.one(2) ? "2026-12-05T10:00:01.250Z" : words[r.below(words.size())];
  for (size_t k = r.below(3); k > 0 && !s.empty(); --k)
    s[r.below(s.size())] = "0123456789:-. TZaF"[r.below(18)];
  const auto ms = isoMs(s);
  t(ms.has_value()), t(ms.value_or(0));
  const auto b = fromHex(s);
  t(b.has_value());
  if (b)
    t(*b);
}
void rooms(Rng &r, told::Told &t) {
  ZoneTracker z({-int(80 + r.below(20)), int(1 + r.below(1000)),
                 int(r.below(10)), int64_t(r.below(4000)),
                 int64_t(r.below(9000))});
  const std::string zones[] = {"hall", "kitchen", "ab", ""},
                    who[] = {"cat", "dog"}, by[] = {"a", "b", "c", "d", "e"};
  for (auto &x : by)
    if (!r.one(5))
      z.setReceiverZone(x, zones[r.one(9) ? 3 : r.below(3)]);
  int64_t now = 0;
  for (int k = 0; k < 60; ++k) {
    now += int64_t(r.below(r.one(9) ? 9000 : 1500));
    const auto &d = who[r.below(2)];
    const auto &x = by[r.below(5)];
    const int rssi = -int(30 + r.below(70));
    const auto c = r.one(6) ? z.expire(d, now) : z.observe(d, x, rssi, now);
    t(c.has_value());
    if (c)
      t(c->device), t(c->from), t(c->to), t(c->timeMs);
    t(z.zoneOf(d));
    if (r.one(20)) {
      const auto saved = z.snapshot();
      for (auto &s : saved) {
        t(s.device), t(s.zone), t(s.candidate), t(s.candidateSince);
        for (auto &q : s.receivers)
          t(q.receiver), t(q.smoothed), t(q.lastMs);
      }
      z.restore(saved);
    }
  }
}
const spoilt::Kind kinds[] = {
    {"frame", frame}, {"envelope", envelope}, {"upload", upload}};
} // namespace
#ifndef LAB
int main() {
  files = load(kFiles);
  const uint64_t expected[] = {0x35965d694c1afb02ull, 0x0911571f47c190e7ull,
                               0x165788f1b872a777ull},
                 random[] = {0x079178df4c843d7eull, 0xc54b2642a1f71be7ull,
                             0x353bc166f02250e7ull};
  int failed = run("devices", files, kinds, expected), k = 0;
  for (auto *f : {adverts, texts, rooms}) {
    Rng r{uint64_t(5 + k)};
    told::Told t;
    for (int i = 0; i < 2000; ++i)
      f(r, t);
    if (t.h != random[k])
      std::printf("random %d: %016llx instead of %016llx\n", k,
                  (unsigned long long)t.h, (unsigned long long)random[k]),
          ++failed;
    ++k;
  }
  return failed;
}
#endif
