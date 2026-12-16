# Algoritma-Donem-Projesi-2026
# C ile Isı ve Termodinamik Hesaplamaları

## Proje Hakkında

Bu proje, C programlama dili kullanılarak geliştirilmiş, temel ısı ve termodinamik hesaplamalarını gerçekleştiren menü tabanlı bir uygulamadır. Program, kullanıcıdan alınan veriler doğrultusunda farklı fiziksel hesaplamalar yapar ve sonuçları ilgili birimleriyle birlikte ekrana yazdırır.

Projenin temel amacı; C programlama dilinde fonksiyon kullanımı, diziler, işaretçiler (pointers), dinamik bellek yönetimi ve kullanıcı girdilerinin kontrolü gibi konuları uygulamalı olarak kullanmaktır.

## Proje İçeriği

Program toplam 9 farklı deneysel hesaplama içerir:

1. **Isı Miktarı Hesaplama:** Bir maddenin sıcaklığını değiştirmek için gereken ısı miktarını hesaplar.
2. **Sıcaklık Değişimi Hesaplama:** Verilen ısı miktarına bağlı olarak sıcaklık değişimini bulur.
3. **Kütle Hesaplama:** Yoğunluk ve hacim değerlerinden kütleyi hesaplar.
4. **Isı Kapasitesi Hesaplama:** Maddenin toplam ısı kapasitesini belirler.
5. **Doğrusal Genleşme Hesaplama:** Sıcaklık değişimine bağlı uzunluk değişimini hesaplar.
6. **Hacimsel Genleşme Hesaplama:** Sıcaklık değişimine bağlı hacim değişimini hesaplar.
7. **Isı İletim Hızı Hesaplama:** Isı iletim katsayısı, alan ve sıcaklık farkını kullanarak ısı transfer hızını hesaplar.
8. **Isıtma Süresi Hesaplama:** Bir maddenin belirli bir sıcaklığa ulaşması için gereken süreyi hesaplar.
9. **Karışımın Son Sıcaklığını Hesaplama:** Farklı sıcaklıklardaki iki maddenin karıştırılması sonucunda oluşan son sıcaklığı bulur.

## Kullanılan Malzemeler

Programda aşağıdaki malzemelere ait fiziksel özellikler kullanılmıştır:

- Alüminyum
- Bakır
- Demir
- Gümüş
- Altın
- Kurşun
- Titanyum
- Cam

Malzemelerin özgül ısı, yoğunluk, doğrusal genleşme katsayısı ve ısı iletim katsayısı değerleri program içerisinde tanımlanmıştır.

## Teknik Özellikler

Proje geliştirilirken aşağıdaki C programlama dili özelliklerinden yararlanılmıştır:

- **Fonksiyonlar:** Hesaplamaların ve ortak işlemlerin ayrı fonksiyonlar hâlinde düzenlenmesi.
- **Diziler:** Malzeme isimlerinin ve fiziksel özelliklerinin saklanması.
- **İşaretçiler (Pointers):** Dizi elemanlarına işaretçi aritmetiği kullanılarak erişilmesi.
- **Dinamik Bellek Yönetimi:** `malloc()` ve `free()` fonksiyonlarıyla bellek tahsisi ve serbest bırakılması.
- **Girdi Kontrolü:** Sayısal olmayan kullanıcı girişlerinin kontrol edilmesi ve geçersiz girişlerde yeniden değer istenmesi.
- **Hata Kontrolü:** Sıfıra bölme gibi geçersiz hesaplama durumlarının önlenmesi.

## Kullanılan Teknolojiler

- C Programlama Dili
- Standart C Kütüphaneleri (`stdio.h`, `stdlib.h`)

## Nasıl Çalıştırılır?

1. Depoyu bilgisayarınıza indirin veya klonlayın.
2. C kodunu bir C derleyicisiyle derleyin.
3. Oluşturulan çalıştırılabilir dosyayı çalıştırın.
4. Ekrandaki menü üzerinden yapmak istediğiniz hesaplamayı seçin.
5. İstenen değerleri girerek hesaplama sonucunu görüntüleyin.

Örnek derleme komutu:

```bash
gcc main.c -o isi_hesaplama
```

Çalıştırma:

```bash
./isi_hesaplama
```

Windows ortamında oluşturulan `.exe` dosyası doğrudan çalıştırılabilir.

## Proje Amacı ve Kazanımlar

Bu proje kapsamında C programlama dilinin temel ve orta seviye özelliklerinin gerçek bir problem üzerinde uygulanması hedeflenmiştir. Aynı zamanda fiziksel formüllerin algoritmaya dönüştürülmesi, kullanıcı girdilerinin işlenmesi ve hesaplama sonuçlarının doğru birimlerle sunulması üzerine çalışılmıştır.

## Geliştirici Notu

Proje, programlama dersi kapsamında hazırlanmış bir uygulamadır. Kodun ve raporun hazırlanma sürecinde yapay zekâ destekli araçlardan da yararlanılmıştır.
