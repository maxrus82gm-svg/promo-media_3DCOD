# V05 · Монтаж сцены «Злая Ядвига»

> Архивная монтажная запись. Ссылки ведут к состоянию проекта до очистки. [Действующие сцены](../../../Exports/README.md)

[Открыть MP4](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V05/Yadviga_V05_Evil_Irina_26s.mp4) · [Инструкция с репликой и точками входа](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V05/Readme_V05.txt) · [Сборка из исходников](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V05/README.txt)

Клип начинается на последнем красном плане V04. На таймлайне проекта поставить его после вступления, на **00:00:20:00**. Отключение завершает эпизод на 00:00:46:00. Сцена со звонком в этот клип не включена.

## Комплект для DaVinci Resolve

Оба архива выдаются вместе с MP4. Распаковать их в одну папку, выбрать таймлайн 1920 × 1080, 24 кадра/с, Rec.709, 48 кГц. Положить все семь дорожек с одного момента. Прозрачность V2–V4 — Straight.

| Архив | Что внутри |
|---|---|
| `Yadviga_V05_DaVinci_1_Actor_Audio.zip` | V1 — лаборатория, V3 — Ядвига, A1 — голос со смехом, A2 — музыка, A3 — звуковые эффекты |
| `Yadviga_V05_DaVinci_2_FX.zip` | V2 — предметы и события на заднем плане, V4 — искры, вылет шара, вспышки и обрыв сигнала |

## Файлы в репозитории

Здесь доступны [фон V1](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V05/V1_V05_Lab.mp4), [голос A1](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V05/A1_V05_Irina.wav), [музыка A2](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V05/A2_V05_Music.wav) и [эффекты A3](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V05/A3_V05_Effects.wav). Для живого дубля отключить A1 и звук обзорного MP4. Ориентиры для диктора находятся в [Readme_V05.txt](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V05/Readme_V05.txt).

Три больших MOV с прозрачностью доступны в выданных ZIP. Восстановить их из репозитория можно командой `bash render.sh --layers` из папки [Sources/V05](https://github.com/maxrus82gm-svg/promo-media_3DCOD/tree/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V05). После сборки дорожки лежат в `rendered/Resolve/`. [Список контрольных сумм](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V05/SHA256_V05.txt) относится к выданным файлам. Другая версия кодека может давать отличающиеся суммы при повторной сборке.
