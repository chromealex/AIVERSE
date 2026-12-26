# beacons

Bluetooth LE sensors, tags and buttons for [Fledge](https://github.com/chromealex/fledge): what their adverts say, and
which room a device is in. It works on bytes that a receiver has already heard, so it needs no radio and no capabilities.

```fdg
use encoding
use beacons
use beacons/rooms

fn main() {
	if let a = beacons.read(encoding.from_hex("0201060916d2fc40016145e6ff") ?? "") {
		for r in a.readings { print(r.value) }   // 97 percent of the battery, -260: -2.6 degrees
	}
	let t = rooms.tracker(rooms.usual(), {"r1": "hall", "r2": "kitchen"})
	if let m = rooms.hear(t, "tag 7", "r1", -60, 0) { print(m.to) }   // hall
}
```

| Module | What |
|---|---|
| `beacons` | iBeacon, Eddystone UID and TLM, BTHome 2 without encryption, heart rate; `read_as` with a `Format` for other makers |
| `beacons/rooms` | the room whose receivers hear a device best, with a lead and a time to hold, so that it does not flicker |

Run `fledge test beacons.fdg` and `fledge test rooms.fdg` to check the package. MIT license.
