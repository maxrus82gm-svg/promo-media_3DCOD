# Злая Ядвига · V14 · Монтаж

> Архивная монтажная запись. Ссылки ведут к состоянию проекта до очистки. [Действующие сцены](../../../Exports/README.md)

[Сцена со звуком](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V14/Yadviga_V14_Review_26s_720p.mp4) · [Разметка и сравнение](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V14/Yadviga_V14_Hands_vs_V13_13s_720p.mp4) · [Кадр 399](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V14/Yadviga_V14_399.png) · [Текст и таймкоды](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V14/Readme_V14.txt)

**В послойной V13 замените только V3 на `V3_V14_Yadviga.mov`.** Оставьте начало клипа на месте. Полная дорожка персонажа длится 26 с, 624 кадра. В ней уже есть прозрачные промежутки. В DaVinci Resolve задайте Normal и Alpha Mode → Straight. Остальные дорожки V13, включая звук, сохраняются. Если в проекте один готовый MP4, замените его целиком на `Yadviga_V14_Evil_Irina_26s.mp4`.

Таймлайн 1920 × 1080, 24 кадра/с, Rec.709, стерео 48 кГц. Сцена начинается на 00:00:00:00 отдельно или на 00:00:20:00 после V04. При просмотре на 16,625 с обратите внимание на сгиб пальцев у сферы, затем на разгибание и движение дальней руки. Для проверки контура временно отключите V2 и V4.

## Как читать повтор

| Время | Изображение |
|---|---|
| 0–4,33 с | Плечи, локти, запястья и цепочки пальцев в замедлении вдвое |
| 4,33–8,67 с | Слева V13, справа V14. Верхняя пара показывает ближнюю руку, нижняя дальнюю. Скорость 50% |
| 8,67–10,83 с | Персонаж на нейтральном фоне с обычной скоростью |
| 10,83–13 с | Бросок со светом и сферой в исходном темпе |

## Полноразмерные материалы

При передаче проекта отдельно выданы оба мастера Full HD, слой V3, кадр до сжатия и повтор Full HD. В Git лежат две копии 720p для просмотра и [все 52 кадра броска в Full HD](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V14/Yadviga_V14_Orb_52f.mp4) без звука. Для работы из репозитория выполните из `Sources/V14` в Linux или WSL команду `bash assemble.sh`. Нужны FFmpeg и FFprobe. В `rendered/` появятся оба мастера Full HD. [Как устроена сборка](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V14/README.txt) · [Контрольные суммы](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V14/SHA256_V14.txt).

Для переозвучки возьмите `Yadviga_V14_Evil_Clean_26s.mp4` и [ME V13](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V13/ME_V13_Music_FX.wav). [Ирину](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V13/A1_V13_Irina.wav) можно включить как временный ориентир. Если нужны раздельные уровни, замените ME [музыкой](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V13/A2_V13_Music.wav) и [эффектами](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V13/A3_V13_Effects.wav). Для совмещения сохраните начальную тишину.

Для восстановления слоя персонажа из исходников используйте `bash cast.sh /путь/к/V3_V13_Yadviga.mov` с исходным слоем из первого архива V13. Все файлы появятся в `rendered/cast/`. Если предыдущего MOV нет, `bash render.sh --layers` формирует полный комплект заново. [Схема V13](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V13/README.md) · [Результаты проверки V14](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/План.md#проверка-v14).
