# Злая Ядвига · V15 · Монтаж

> Архивная монтажная запись. Ссылки ведут к состоянию проекта до очистки. [Действующие сцены](../../../Exports/README.md)

[Сцена со звуком](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V15/Yadviga_V15_Review_26s_720p.mp4) · [Разметка и сравнение](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V15/Yadviga_V15_Sleeve_vs_V14_13s_720p.mp4) · [Кадр 401](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V15/Yadviga_V15_401.png) · [Текст и таймкоды](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V15/Readme_V15.txt)

**При переходе с V14 обновите только дорожку персонажа V3.** Файл `V3_V15_Yadviga.mov` занимает полные 26 с. Сохраните положение, точку входа, режим Normal и прямой альфа-канал Straight. Остальные дорожки, включая звук, остаются прежними. Если на таймлайне один MP4, замените его целиком на `Yadviga_V15_Evil_Irina_26s.mp4`.

Таймлайн 1920 × 1080, 24 кадра/с, Rec.709, стерео 48 кГц. Начало сцены на 00:00:00:00 или на 00:00:20:00 после вступления V04. Кадр 401 со скриншота находится на 00:00:16:17 или на 00:00:36:17 после вступления.

## Как читать повтор

| Время | Изображение |
|---|---|
| 0–4,33 с | Слева кромка V14, справа V15. Пунктир соединяет две крайние точки среза. Бирюзовая дуга справа прогибается в сторону локтя |
| 4,33–8,67 с | Две версии на половинной скорости без линий. Сверьте положение ладони при раскрытии |
| 8,67–10,83 с | Персонаж V15 на нейтральном фоне с обычной скоростью |
| 10,83–13 с | Сцена со светом и сферой |

## Где взять полные версии

Владелец получает два MP4 в Full HD, V3, повтор и стоп-кадр отдельно. В Git лежат обзорные копии 720p и [фрагмент из 52 кадров](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V15/Yadviga_V15_Orb_52f.mp4) в Full HD без звука. Для сборки полных MP4 из Git запустите `bash assemble.sh` из `Sources/V15` в Linux или WSL с FFmpeg и FFprobe. Результаты появятся в `rendered/`.

Для переозвучки возьмите `Yadviga_V15_Evil_Clean_26s.mp4` и [ME V13](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V13/ME_V13_Music_FX.wav). [Ирину](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V13/A1_V13_Irina.wav) можно включить как временный ориентир. Если нужны раздельные уровни, замените ME [музыкой](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V13/A2_V13_Music.wav) и [эффектами](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V13/A3_V13_Effects.wav). Для совмещения сохраните начальную тишину.

Для пересборки броска выполните `bash cast.sh /путь/к/V3_V14_Yadviga.mov`. При отсутствии старого MOV весь комплект можно отрисовать командой `bash render.sh --layers`. [Инструкция](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V15/README.txt) · [Проверки](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/План.md#проверка-v15) · [Контрольные суммы](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V15/SHA256_V15.txt).
