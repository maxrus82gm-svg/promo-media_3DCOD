# Злая Ядвига · V07 · Монтаж

> Архивная монтажная запись. Ссылки ведут к состоянию проекта до очистки. [Действующие сцены](../../../Exports/README.md)

[Посмотреть сцену со звуком](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V07/Yadviga_V07_Evil_Irina_26s.mp4) · [Сравнить движение с V06](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V07/Yadviga_V07_vs_V06_10s.mp4) · [Текст и точки входа для диктора](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V07/Readme_V07.txt)

Сцена длится 26 секунд. Таймлайн 1920 × 1080, 24 кадра/с, Rec.709, стерео 48 кГц. Совместите начала всех выбранных файлов. Для отдельного ролика начало на 00:00:00:00, для склейки после вступления V04 на 00:00:20:00.

## Что сравнить с V06

В десятисекундном сравнении слева V06, справа V07. Камера закреплена. В начале виден край волос над ухом, с 2 с — шея и воротник, с 4,96 с — движение прядей, с 7,88 с — улыбка и смех. В основной сцене смех начинается с 24,65 с. Перед первым «ха» камера останавливается.

## Если нужно заменить голос

1. Положите на V1 [чистое изображение](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V07/Yadviga_V07_Evil_Clean_26s.mp4). Оно совпадает с версией для просмотра и не содержит звуковых потоков.
2. На A2 положите [музыку с эффектами без речи](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V07/ME_V07_Music_FX.wav). Можно управлять их громкостью отдельно, если взять [музыку](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V07/A2_V07_Music.wav) и [эффекты](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V07/A3_V07_Effects.wav) вместо ME.
3. Включите [временный голос Ирины](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V07/A1_V07_Irina.wav) для репетиции. Первая фраза начинается через 0,24 с. Смех приходится на 24,65, 24,95 и 25,25 с.
4. Запишите голос диктора на свободную дорожку. Отключите A1 целиком, включая эхо и смех. Проверьте совпадение губ на крупных планах. Файл для просмотра уже содержит звук, его не нужно добавлять в монтаж.

Всё для переозвучки, кроме самого изображения, собрано в `Yadviga_V07_Audio_26s.zip`. При изменении темпа диктора может понадобиться новая разметка губ в [исходниках](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V07/voice.py).

## Если нужно менять изображение

Вместо чистого MP4 используйте четыре синхронных слоя. Оба ZIP распакуйте вместе. Клипы V2–V4 имеют прямой альфа-канал, установите Normal и при необходимости Clip Attributes → Alpha Mode → Straight.

| Файл | Слой | Где лежит |
|---|---|---|
| [V1_V07_Lab.mp4](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V07/V1_V07_Lab.mp4) | Фон лаборатории | DaVinci 1 |
| V2_V07_Action.mov | Проекты, куб, переключатели, роботы, город и Земля | DaVinci 2 |
| V3_V07_Yadviga.mov | Персонаж с панелью и мечом на прозрачности | DaVinci 1 |
| V4_V07_Light.mov | Искры, блики касания, вылет шара и обрыв сигнала | DaVinci 2 |

В `Yadviga_V07_DaVinci_1_Actor_Audio.zip` есть и все четыре WAV. В `Yadviga_V07_DaVinci_2_FX.zip` лежат оба слоя эффектов. Каждый архив содержит инструкцию. В V07 изменены движения камеры и привязка блика к глазам. Берите V2–V4 одной версии. Внутри V3 панель отделена от руки в коде. Она остаётся в кадре с Ядвигой при отключении V1 и V2.

В репозитории есть оба MP4, сравнение, подложка V1, WAV и [код сборки](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V07/README.txt). Большие MOV выданы в архивах. Восстановить их можно командой `bash render.sh --layers` из [Sources/V07](https://github.com/maxrus82gm-svg/promo-media_3DCOD/tree/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V07). [Контрольные суммы выданных файлов](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V07/SHA256_V07.txt) и [результаты проверок](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/План.md#проверка-v07).
