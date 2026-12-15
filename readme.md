# Malzeme Laboratuvarı Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği Bölümü **Algoritmalar ve Programlama** dersi (2026-2027 Güz Dönemi) proje ödevi kapsamında C dili ile geliştirilmiş konsol tabanlı laboratuvar simülasyonudur.

## Proje Hakkında
Bu uygulama, bir malzeme mühendisinin laboratuvarda **8 farklı mühendislik malzemesi** (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam) üzerinde gerçekleştirdiği **9 farklı ısıl ve termomekanik deneyi** simüle eder. Tüm çıktılar mühendis adı ve sicil numarasıyla birlikte düzenli bir **"Deney Tutanağı"** formatında sunulur.

## İçerdiği Deneyler
1. **Isı Miktarı Deneyi** ($Q = m \cdot c \cdot \Delta T$)
2. **Sıcaklık Değişimi Deneyi** ($\Delta T = \frac{Q}{m \cdot c}$)
3. **Kütle Ölçüm Deneyi** ($m = \rho \cdot V$)
4. **Isı Sığası Deneyi** ($C = \rho \cdot V \cdot c$)
5. **Boyca Uzama Deneyi** ($\Delta L = L_0 \cdot \alpha \cdot \Delta T$)
6. **Hacimce Genleşme Deneyi** ($\Delta V = V_0 \cdot 3\alpha \cdot \Delta T$)
7. **Isı İletimi Deneyi** ($P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$)
8. **Isıtıcı Süresi Deneyi** ($t = \frac{m \cdot c \cdot \Delta T}{P}$)
9. **Isıl Denge (Kalorimetre) Deneyi** ($T_{son} = \frac{m_1 \cdot c \cdot T_1 + m_2 \cdot c_{su} \cdot T_2}{m_1 \cdot c + m_2 \cdot c_{su}}$)

## Teknik Özellikler
- **Dil:** Standart C (C11) — Harici grafik arayüzü içermez.
- **Veri Yapısı:** `struct` kullanılmadan aynı indisli paralel diziler.
- **Bellek Yönetimi:** Her deneyde `malloc` ile dinamik sonuç dizisi tahsisi ve işlem sonunda `free` ile bellek iadesi.
- **İşaretçi (Pointer) Aritmetiği:** Dizi elemanlarına `*(ptr + i)` biçiminde erişim.
- **Girdi Doğrulama:** Negatif olamayan büyüklükler için ternary operatör (`?:`) ile mutlak değer dönüşümü ve sıfıra bölme hatalarına karşı koruma.

## Derleme ve Çalıştırma
```bash
gcc -Wall -Wextra -std=c11 main.c -o simulasyon
./simulasyon
