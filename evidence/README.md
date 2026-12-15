# Historical test evidence

[results.json](results.json) records reported measurements and their limitations. [stability-samples.csv](stability-samples.csv) is a numeric-only transformation of 191 historical mixed-use samples. These files were prepared locally without contacting the device. Original report hashes identify the private audit inputs; raw logs and unreviewed screenshots are excluded; the explicitly approved historical test frames are linked from the repository README. No new physical test, independent acceptance, or long-term security validation is implied.

The 918-second run reported zero crash/ANR/watchdog events. Five first-boot third-party ANRs and a separate Play background crash are outside that run and remain disclosed. Browser memory exceeded the original +10 MB criterion. Interrupted tests are not counted as passes. Video patterns can be simpler than real films. RGB565/ColorFade changes work around triggers and do not repair the proprietary Mali driver.

R2 metric correction: original U_mb is **MemTotal minus MemFree, Buffers, Cached, SwapCached, AnonPages, Slab, KernelStack and PageTables**, divided by 1024. It is not total used RAM or dumpsys Lost RAM. The public column is now unaccounted_memory_proxy_mb; numeric values are unchanged. Free-plus-cache is MemFree + Cached - Shmem. Values recorded as MB are binary-scaled (MiB).

191 samples cover t=5–902 s (897-second span), whereas the historical loop reports 918 s. The plotting lines connect observations without extrapolation or smoothing; shaded edges lack samples. [Sampling definitions](SAMPLING.json), [memory chart](../media/memory.png), [temperature chart](../media/soc-temperature.png), [video chart](../media/video-performance.png). Test duration is not full-window sampled coverage.
