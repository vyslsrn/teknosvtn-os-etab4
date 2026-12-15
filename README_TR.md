[English](README.md) | **Türkçe**

# TeknoSvtn OS 1.0

### General Mobile e-tab4 için Android restorasyonu ve mühendislik çalışması

![scope: partial source-only](media/badge-scope.svg) ![reference: Android 7.1.2](media/badge-reference.svg) ![architecture: ARMv7](media/badge-architecture.svg) ![evidence: historical device tests](media/badge-evidence.svg) ![release: source](media/badge-visibility.svg)

**mehmet**, Exynos 4412 / Mali-400 e-tab4 varyantı için belgelenmiş, resmi olmayan **Android 7.1.2 / LineageOS 14.1** restorasyon projesidir. Dondurulmuş **A11.1 kişisel derlemesi**, geçmiş fiziksel cihaz testlerinin referansıdır. Bu depo **kısmi kaynak ve mühendislik belgeleri** paylaşır.

> **Kapsam:** kaynak yamaları, seçilmiş bağımsız kod ve geçmiş kanıtlar. Paket tam ROM'u yeniden üretmeye veya kurmaya yetmez. Flash edilebilir imaj, GApps, APK yükleri, tescilli üretici ikilileri ve imza anahtarları içermez. Android 7 ve kayıtlardaki WebView 119 güncel güvenlik desteği almaz; şifreleme desteklenmez, Bluetooth çalışmaz.

## Projeyi inceleyin

[Donanım](docs/HARDWARE.md) · [Geliştirme geçmişi](docs/DEVELOPMENT.md) · [Yama ön koşulları](docs/PATCH_PREREQUISITES.md) · [Derleme kapsamı](docs/BUILD.md) · [Test kanıtları](evidence/README.md) · [Bilinen sınırlar](docs/KNOWN_LIMITATIONS.md) · [Lisanslar](docs/LICENSING.md)

## Referans donanım ve yapılandırma

| Öğe | Kayıtlardaki referans |
|---|---|
| Cihaz | General Mobile e-tab4, **mehmet / willow**, micro-USB varyantı |
| SoC / grafik | Exynos 4412, dört çekirdek ARMv7 / Mali-400 |
| Ekran / depolama | 1280×800 / 16 GB sınıfı eMMC |
| Test yapılandırması | CPU tavanı 1400 MHz, 256 MB ZRAM, geçmiş testte SELinux **Enforcing** |
| Yazılım | A11.1 Android 7.1.2 / LineageOS 14.1; kişisel testlerde GApps kullanıldı |

[Donanım kanıtı ve ölçüm sınırları](docs/HARDWARE.md). Nominal kapasite ve yapılandırılmış sınırlar yeni donanım ölçümü değildir.

## Geliştirme ve mühendislik değişiklikleri

| Aşama | Kayıtlardaki çalışma |
|---|---|
| 8–9 Aralık 2026 | v004 çevrimdışı uyumluluk çalışması ve sabit kaynak kayıtları; çevrimdışı kontroller cihaz kabulü sayılmadı. |
| 10–11 Aralık | Başarısız Windows/Linux Fastboot RAM aktarım teşhisleri; tek bir kesin kök neden kanıtlanmadı. |
| 12–14 Aralık | Gralloc içe aktarma takibi, A7 güç/regülatör/sinyal çalışması, medya sınırları ve uygulama/Launcher bütünleştirmesi. |
| 15 Aralık | A11 fiziksel hataları, A11.1 geçici çözümleri ve sınırlı regresyon testleri, ardından devir sıfırlaması. Alıcının kurulum kontrolleri bekliyor. |

| Alan | Geçmiş sorun → belgelenmiş değişiklik |
|---|---|
| Grafik tamponları | Yabancı UMP tanıtıcıları süreçler arasında yeniden kullanılabiliyordu → bağımsız gralloc katmanı tanıtıcıları takip edip içe aktarıyor. Stok kullanıcı alanı ikilisi hariç. |
| Yazılım videosu | A11 YV12 yolunda siyah görüntü ve bellek kaybı → RGB565 dönüşümü ve süreç içi YV12 hata koruması. Tescilli Mali kök kusurları sürüyor. |
| Ekran gücü | A11 onuncu ekran-kapatma döngüsünde çöktü → isteğe bağlı ColorFade `ro.display.disable_color_fade=1` ile kapatıldı; A11.1'de 40/40 temiz döngü kaydedildi. |
| Multimedya / kamera | Otomatik çözücü seçimi bildirilen boyut/blok sayısını denetliyor; HAL1 kamera eski PhotoModule yolunu kullanıyor. |
| Açılış profili | A11 CleanProfile sınıfları kırpılmıştı → A11.1'de bu kırpma kapatıldı. Hariç tutulan cihaz ağacı düzeltmesi burada sağlanmak yerine belgelendi. |

[Kronoloji ve önce/sonra sınırları](docs/DEVELOPMENT.md) · [Kesin bayraklar, özellikler ve hariç çalışma zamanı bağımlılıkları](docs/PATCH_PREREQUISITES.md). Bu geçici çözümler sürücünün tamamen onarıldığı anlamına gelmez.

## Geçmiş A11.1 test sonuçları

Bunlar mevcut raporlar ve sınırlı ölçümlerdir; **yeni test, güvenlik sertifikası veya garanti değildir**.

| Gözlem | Kayıtlı sonuç ve sınır |
|---|---|
| Çevrimdışı mantıksal kontrol | 83/83 raporlandı; yayın için yeniden çalıştırılmadı |
| Uyku / uyanma | 40/40 temiz döngü |
| Ardışık video | 15 video; Lost RAM 62,6–64,4 MB |
| Karma kullanım | 918 sn; bu koşuda 0 çökme / 0 ANR / 0 watchdog; en çok 67 C SoC |
| Donanım H.264 | 1280×720 ve 1280×800: 30,0 fps |
| Yazılım VP8 / VP9 | Kayıtlı test desenlerinde yaklaşık 30 fps |
| Yazılım H.264 1080p | Sade 29,6 fps; ağır 27,8 fps ve en uzun 551,7 ms (~552 ms) aralık |
| Tarayıcı belleği | +11–16 MB, +10 MB hedefini aştı; tekrarlarda biriken artış görülmedi |
| Sıfırlama öncesi fiziksel kontroller | Parmak, hoparlör ve Kurulum Merkezi kurulumu geçti olarak raporlandı |
| Sıfırlama sonrası | Yalnız dil ekranı kullanıcı tarafından doğrulandı; sihirbaz, yeni hesapla Play kurma/güncelleme ve kalıcılık **PENDING_RECIPIENT** |

Beş ilk-açılış üçüncü taraf ANR'si ve Play JNI/arka plan çökmesi, sıfır-ANR karma kullanım koşusundan ayrı gözlendi. Eski A11 beş saniyelik VP8 Lost RAM değişimi (60,9→127,2 MB) ile başka koşudaki 528 MB tepe farklı koşullardaydı; eş iş yüküne dayalı iyileşme oranı iddia edilmiyor. [Ayrıntılı sonuçlar ve sınırlar](evidence/results.json).

## Ölçümler ve gerçek geçmiş ekran görüntüleri

Rapordaki test **918 saniye** sürdü. **191 CSV örneği 5–902. saniyeler arasında**, **897 saniyelik örnekleme aralığındadır**. Gri kenarlarda örnek yoktur. U, hesaplanmayan bellek göstergesidir; **toplam kullanılan RAM veya dumpsys Lost RAM değildir**. [Tanımlar ve sayısal veri](evidence/SAMPLING.json).

![Geçmiş bellek örnekleri](media/memory.png)
![Geçmiş SoC sıcaklık örnekleri](media/soc-temperature.png)
![Geçmiş video performansı](media/video-performance.png)

Aşağıdakiler gerçek arşiv oynatma-test kareleridir: yatay H.264 ve dikey VP8. Hesap/cihaz kimliği veya metinsel görüntü metaverisi içermez; uydurma ya da sıfırlama sonrası kurulum kanıtı değildir. Sahibi yayınlanmalarını onayladı; daha geniş yeniden kullanım otomatik lisanslanmadı.

![Gerçek geçmiş H.264 yatay karesi](media/historical-h264-720p.png)
![Gerçek geçmiş VP8 dikey karesi](media/historical-vp8-portrait.png)

## Dahil kaynaklar ve yeniden üretim sınırları

- [A7 çekirdeğinin izlenen kaynak farkı, tabanı ve yapılandırması](kernel/PROVENANCE.json); [üretilmiş/kopyalanmış 12 kaynağın kökenleri](kernel/GENERATED_SOURCE_ORIGINS.json).
- [Beş çerçeve/kamera yaması](docs/PATCH_PROVENANCE.json), [üç dosyalık Apache Launcher Java alt kümesi](docs/LAUNCHER_SUBSET.json) ve [bağımsız gralloc kaynağı](src/gralloc/README.md).
- Mühendislik belgeleri, geçmiş sayısal kanıtlar, grafikler, seçilmiş test kareleri ve [iki dilli kaynak sürüm notları](docs/RELEASE_NOTES.md).

Beş bileşenin tabanı **yalnız dokunulan dosyalar için** doğrulandı; bütün güncel HEAD'ler veya tam ROM manifesti doğrulanmadı. Beş shipped/kopya çekirdek dosyası kökeniyle eşleşiyor; yedi üretilmiş çıktının girdileri/kuralları belirlendi, bunların altısı yeniden üretilmedi. Kesin derleyici kökeni ve tam karşılık gelen kaynak yeniden üretimi açık. Yayın için yeniden derleme yapılmadı.

Hak/köken belirsizlikleri nedeniyle cihaz/üretici ağaçları, Kurulum Merkezi kaynağı, tam Launcher markalama/varlıkları ve tescilli çalışma zamanı bileşenleri hariçtir. [Kaynak ayrıştırması](docs/SOURCE_SEPARATION.md) ve [bağımlılıklar](docs/DEPENDENCIES.md). Referans derleme tarifi **yalnız atılabilir kaynak checkout'unda kullanılmalı; özgün çalışan projede asla çalıştırılmamalıdır**.

## Sınırlar, lisanslar ve katkı

Android 7.1.2/WebView 119 eski güvenlik tabanlarıdır. Bluetooth ve depolama şifrelemesi yoktur; pil ömrü ve saatler süren güvenilirlik ölçülmedi. Google'sız derleme cihazda sınanmadı. RGB565 renk basamaklanması yapabilir; ağır 1080p takılabilir, testlere dayalı öneri 720p'dir. Alıcının kurulum/hesap/güncelleme/kalıcılık kontrolleri bekliyor. [Tüm sınırlar](docs/KNOWN_LIMITATIONS.md).

**Tek genel lisans yoktur:** çekirdek GPLv2/dosya bazlı şartları korur; seçili Android/Launcher ve bağımsız katman kodu Apache-2.0; özgün belge/test özeti/grafikler CC BY 4.0 kapsamındadır. İki geçmiş ekran karesi için ayrı sahip yayın izni vardır. [LICENSE](LICENSE), [NOTICE](NOTICE) ve upstream atıfları korunmalıdır.

[Katkı ve hata raporu](CONTRIBUTING.md) · [Güvenlik politikası](SECURITY.md). Proje resmî değildir, güncel güvenlik bakım taahhüdü yoktur; LineageOS, Google veya General Mobile tarafından onaylanmaz. [`v1.0-source` sürümü](https://github.com/vyslsrn/teknosvtn-os-etab4/releases/tag/v1.0-source) bu kısmi kaynak ve belge kapsamını paylaşır; kurulum kiti değildir.
