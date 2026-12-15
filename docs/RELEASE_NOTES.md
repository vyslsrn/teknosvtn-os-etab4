# TeknoSvtn OS 1.0 — Source & Engineering Documentation

[English](#english) | [Türkçe](#türkçe)

## English

TeknoSvtn OS 1.0 documents Android 7.1.2 / LineageOS 14.1 restoration for the General Mobile e-tab4 (mehmet, Exynos 4412, Mali-400). This release shares partial source and engineering documentation, not a reproducible or installable complete ROM.

### Included work
- A7 tracked kernel diff/configuration and reference recipe, with generated/copied source origin records.
- Five framework/camera patches: decoder dimensions/block limits, RGB565 software video conversion, YV12 failure guard, optional ColorFade and HAL1 camera selection.
- Three Apache-licensed Launcher Java paging files as a partial diff, and independent Apache-licensed gralloc shim source.
- English/Turkish documentation, historical numeric data, three charts, and two owner-approved real test-pattern frames.

### Historical evidence
Reports record 83/83 offline logical checks, 40/40 sleep/wake cycles, 15 videos with Lost RAM 62.6–64.4 MB, and a 918-second mixed-use run with zero crash/ANR/watchdog events and maximum SoC 67 C. The 191 CSV samples cover t=5–902 s, a 897-second sampling window. Hardware H.264 720/800p measured 30 fps; software VP8/VP9 about 30 fps. Heavy software 1080p measured 27.8 fps with a 551.7 ms maximum interval; light patterns 29.6 fps. These are finite past measurements, not new tests or a warranty.

### Limits and distribution
Five first-boot third-party ANRs and a Play background/JNI crash were observed separately; browser retention +11–16 MB exceeded the +10 MB target. Mali root defects remain behind workarounds. Android 7/WebView 119 are obsolete security baselines; no Bluetooth or encryption, no battery-life measurement. No-GApps build and recipient setup/new-account Play updates/persistence remain unverified.

No ROM images, GApps, APKs, proprietary vendor binaries, signing keys, raw logs or private audit files are attached. Ambiguous device/setup-center/full Launcher assets remain excluded. Exact complete-ROM source/manifest/compiler reproduction is not claimed. Existing GPL/Apache notices remain; original documentation/summaries/charts use CC BY 4.0; screenshots retain separate publication permission.

**Partial source and engineering documentation release. Complete-ROM reproducibility and installability are not claimed.**

---

## Türkçe

TeknoSvtn OS 1.0, General Mobile e-tab4 (mehmet, Exynos 4412, Mali-400) için Android 7.1.2 / LineageOS 14.1 restorasyonunu belgeler. Bu sürüm kısmi kaynak ve mühendislik belgelerini paylaşır; yeniden üretilebilir veya kurulabilir tam ROM değildir.

### Dahil çalışma
- A7 izlenen çekirdek farkı/yapılandırması ve referans tarif; üretilmiş/kopya kaynak köken kayıtları.
- Beş çerçeve/kamera yaması: çözücü boyut/blok sınırları, RGB565 yazılım videosu, YV12 hata koruması, isteğe bağlı ColorFade ve HAL1 kamera seçimi.
- Kısmi fark olarak üç Apache lisanslı Launcher Java sayfalama dosyası ve bağımsız Apache lisanslı gralloc katmanı.
- İngilizce/Türkçe belgeler, geçmiş sayısal veri, üç grafik ve sahibi tarafından onaylanmış iki gerçek test deseni karesi.

### Geçmiş kanıtlar
Raporlarda 83/83 çevrimdışı mantıksal kontrol, 40/40 uyku/uyanma, 15 videoda Lost RAM 62,6–64,4 MB; 918 saniyelik karma kullanımda 0 çökme/ANR/watchdog ve en çok 67 C SoC bulunur. 191 CSV örneği 5–902. saniyeleri, yani 897 saniyelik örnekleme aralığını kapsar. Donanım H.264 720/800p 30 fps, yazılım VP8/VP9 yaklaşık 30 fps; ağır yazılım 1080p 27,8 fps ve en uzun 551,7 ms aralık, sade desen 29,6 fps ölçüldü. Bunlar sınırlı geçmiş ölçümlerdir; yeni test veya garanti değildir.

### Sınırlar ve dağıtım
Beş ilk-açılış üçüncü taraf ANR'si ve Play arka plan/JNI çökmesi ayrı gözlendi; tarayıcı belleği +11–16 MB ile +10 MB hedefini aştı. Mali kök kusurları geçici çözümlerin arkasında sürüyor. Android 7/WebView 119 eski güvenlik tabanlarıdır; Bluetooth/şifreleme yok, pil ömrü ölçülmedi. Google'sız derleme ve alıcının kurulum/yeni hesapla Play güncellemesi/kalıcılık kontrolleri doğrulanmadı.

ROM imajı, GApps, APK, tescilli üretici ikilisi, imza anahtarı, ham log ve özel denetim dosyası eklenmedi. Belirsiz cihaz/Kurulum Merkezi/tam Launcher varlıkları hariçtir. Kesin tam-ROM kaynak/manifest/derleyici yeniden üretimi iddia edilmez. Mevcut GPL/Apache bildirimleri korunur; özgün belge/özet/grafikler CC BY 4.0, ekran kareleri ayrı yayın izni kapsamındadır.

**Kısmi kaynak ve mühendislik belgeleri sürümü. Tam ROM yeniden üretilebilirliği veya kurulabilirliği iddia edilmez.**
