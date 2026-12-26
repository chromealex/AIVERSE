# lipsync

Moves a mouth to speech for [Fledge](https://github.com/chromealex/fledge): from a recording, or from the text when
there is none. The result is a list of keys with one of six mouth shapes; `at` blends them for a moment, as weights for
the shapes of a face. For the look only: it uses floating point. No capabilities.

```fdg
use lipsync

fn main() {
	let keys = lipsync.read("Hello there!", 1.5)
	print(len(keys))
	let w = lipsync.at(keys, 0.3)   // rest, aa, ee, oh, fv, mbp
	print(w[2])
}
```

| Function | What |
|---|---|
| `lipsync.hear(samples, rate, settings)` | the keys for a recording with one channel, by loudness, changes of sign and high against low sound |
| `lipsync.read(text, seconds)` | the keys for a text in Latin letters: vowels take longer, punctuation is a pause |
| `lipsync.at(keys, time)` | the weights of the six shapes |
| `lipsync.usual()` | settings for speech at a normal level |

Run `fledge test lipsync.fdg` to check the package. MIT license.
