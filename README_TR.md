[English](README.md) | **Türkçe**

# General Mobile e-tab4 için TeknoSvtn OS 1.0

**mehmet**, Exynos 4412, ARMv7 ve Mali-400 için LineageOS 14.1 tabanlı resmi olmayan Android 7.1.2 çalışmasıdır. Bu paket, dondurulmuş A11.1 kişisel derlemesini referans alan **kısmi kaynak inceleme paketidir**. Flash edilebilir ROM ve Google uygulamaları içermez. Android 7 ve kayıtlardaki WebView 119 güncel güvenlik desteği almaz; şifreleme desteklenmez, Bluetooth çalışmaz. Hassas kullanım önerilmez.

## Fiilen bulunanlar

- [Çekirdek tabanı, izlenen kaynak farkı ve yapılandırma](kernel/PROVENANCE.json); genel yol kullanan derleme tarifi. Tam karşılık gelen kaynak bütünlüğü açık: [derleme sınırları](docs/BUILD.md).
- Apache lisanslı beş çerçeve/kamera yaması ve üç Java dosyasından oluşan Launcher sayfalama alt kümesi: çözücü sınırları, RGB565 dönüşümü, YV12 hata koruması, isteğe bağlı ColorFade ve HAL1 kamera seçimi. [Köken kaydı](docs/PATCH_PROVENANCE.json).
- [Geçmiş test kanıtları](evidence/README.md), [sınırlar](docs/KNOWN_LIMITATIONS.md), [lisans envanteri](docs/LICENSING.md) ve [kaynak sürüm notu](docs/RELEASE_NOTES.md).

Cihaz/üretici ağacı, tam Launcher markalama/simgeleri ve Kurulum Merkezi kaynağı hak/köken eksikleri nedeniyle dışarıdadır. Bağımsız [gralloc katmanı kaynağı](src/gralloc/README.md), kapsamı belirli sahip onayıyla Apache-2.0 olarak eklendi. Paket tam ROM'u yeniden üretmeye veya kurmaya yetmez. Kesin ROM manifesti sağlandığı iddia edilmez. [Bağımlılıklar](docs/DEPENDENCIES.md).

## Geçmiş A11.1 sonuçları

Mevcut raporlarda 83/83 çevrimdışı mantıksal kontrol, 40/40 uyku/uyanma, 15 videoda Lost RAM 62,6–64,4 MB; 918 saniye karma kullanımda 0 çökme/ANR/watchdog ve en çok 67 C SoC kaydedildi. Donanım H.264 720/800p 30 fps, yazılım VP8/VP9 yaklaşık 30 fps ölçüldü. Ağır yazılım 1080p 27,8 fps ve 552 ms takılma, sade desen 29,6 fps verdi. Bunlar sınırlı geçmiş ölçümlerdir.

Parmak, hoparlör ve Kurulum Merkezi kurulumu sıfırlamadan önce geçti. Sonrasında yalnız dil ekranı kullanıcı tarafından doğrulandı; sihirbaz, yeni hesapla Play kurma/güncelleme ve yeniden başlatma sonrası kalıcılık alıcının doğrulamasını bekliyor. Ayrı ilk açılışta beş üçüncü taraf ANR ve Play arka plan çökmesi görüldü. Tarayıcı belleği +11–16 MB ile +10 MB hedefini aştı; tekrarlarda biriken artış görülmedi. [Ölçümler](evidence/results.json).

## Lisans ve katkı

Tek genel proje lisansı atanmadı; [LICENSE](LICENSE), [NOTICE](NOTICE) ve özgün bildirimler korunur. Hakları çözülmemiş içerik yayımlanmaz. LineageOS, Google veya General Mobile'ın resmi ya da güvenli biçimde sürdürülen ürünü değildir; garanti/güvenlik bakım taahhüdü yoktur.

[Katkı](CONTRIBUTING.md), [güvenlik](SECURITY.md), [English](README.md). Önerilen depo/etiket `teknosvtn-os-etab4`, `v1.0-source`; kaynak deposu PRIVATE durumdadır.

## Donanım ve geliştirme

Referans: Exynos 4412 dört çekirdek ARMv7, Mali-400, 1280×800 ekran, 16 GB sınıfı eMMC; test edilen CPU tavanı 1400 MHz, ZRAM 256 MB. Fiziksel RAM rezervasyonları Android boş bellek miktarından ayrıdır. [Donanım kanıt sınırları](docs/HARDWARE.md), [kronoloji ve önce/sonra](docs/DEVELOPMENT.md), [yama ön koşulları](docs/PATCH_PREREQUISITES.md), [kaynak ayrıştırması](docs/SOURCE_SEPARATION.md).

## Geçmiş ölçümler ve gerçek ekran görüntüleri

Rapordaki test süresi **918 saniye**; **191 CSV örneği 5–902. saniyeler arasında**, yani 897 saniyelik aralıktadır. Gri kenar aralıklarında örnek yoktur. U göstergesi toplam kullanılan RAM veya dumpsys Lost RAM değildir. [Metrik tanımları](evidence/SAMPLING.json).

![Geçmiş bellek örnekleri](media/memory.png)
![Geçmiş SoC sıcaklık örnekleri](media/soc-temperature.png)
![Geçmiş video performansı](media/video-performance.png)

Aşağıdakiler arşivdeki gerçek test deseni kareleridir; kimlik bilgileri açısından görsel olarak incelendi, EXIF/metin/zaman metaverisi bulunmadı. Uydurma ekran yoktur. Sıfırlama sonrası kurulumun tamamlandığını kanıtlamazlar. Sahibi iki karenin yayın hakkını ve dahil edilmesini onayladı; bunlara otomatik olarak genel yeniden kullanım lisansı verilmedi.

![Gerçek geçmiş H.264 yatay karesi](media/historical-h264-720p.png)
![Gerçek geçmiş VP8 dikey karesi](media/historical-vp8-portrait.png)

## Yeniden üretim ve inceleme durumu

Çekirdek tarifi **yalnız atılabilir bir kaynak checkout'unda kullanılmalı; özgün çalışan projede asla çalıştırılmamalıdır**. Önce [derleme ve açık eksikler](docs/BUILD.md) okunmalıdır. Dört Android bileşeninin taban commitleri arşivden bulundu ve yamalar geri alındığında dokunulan dosyalar kamuya açık upstream içerikleriyle eşleşti; bütün güncel depo HEAD'leri kanıtlanmış sayılmaz. İzlenmeyen 12 çekirdek dosyasının kökeni belirlendi: beşi birebir shipped kopya, yedisi üretilmiş çıktı. Yeniden derleme yapılmadı. Tam ROM yeniden üretimi için eksik kaynak-only paketidir; lisans/yazar kararları kaydedildi. Herkese açık yayın veya GitHub Release yapılmadı.
