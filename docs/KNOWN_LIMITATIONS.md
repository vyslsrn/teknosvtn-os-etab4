# Known limitations

- Android 7.1.2 and WebView 119 are obsolete security baselines; no security maintenance commitment. Data encryption unsupported; Bluetooth unavailable. Battery temperature sensor absent and battery life not measured.
- RGB565 and disabled ColorFade avoid legacy Mali failure paths. Root proprietary driver defects remain; RGB565 can introduce colour banding.
- Heavy software 1080p stutters; 720p is the tested recommendation. Software codecs were not disabled.
- A11 five-second VP8 Lost RAM 60.9 to 127.2 MB and a different run peaking at 528 MB have different conditions; they are not identical comparisons.
- Browser retained +11–16 MB exceeds original +10 MB target; repeats showed no accumulating trend.
- Five first-boot third-party ANRs; Play JNI/background crash observed and unresolved. Update flow untested. Calculator correction (R2): the earlier 151-second reading is withdrawn as a measurement-tool error per the owner's review correction. The retained original acceptance report verifies three subsequent launches of 0.6–1.1 seconds, but still describes the earlier cause as unknown; no archived tool-error diagnosis was located. The 151-second value is not treated as verified device latency.
- Touch/speaker/setup-center installation passed before reset. After reset only the language screen was confirmed; setup wizard, new-account login/install/update and persistence PENDING_RECIPIENT. Historical wizard could crash when Wi-Fi was disabled.
- No-GApps build untested on hardware; hours of stability and clean-boot duration unmeasured. No ROM binary distribution.
