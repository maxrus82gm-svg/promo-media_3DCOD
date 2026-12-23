# Злая Ядвига · V08 · Монтаж

> Архивная монтажная запись. Ссылки ведут к состоянию проекта до очистки. [Действующие сцены](../../../Exports/README.md)

[Посмотреть сцену со звуком](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V08/Yadviga_V08_Evil_Irina_26s.mp4) · [Сравнить движение с V07](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V08/Yadviga_V08_vs_V07_10s.mp4) · [Текст и точки входа для диктора](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V08/Readme_V08.txt)

Сцена длится 26 секунд. Таймлайн 1920 × 1080, 24 кадра/с, Rec.709, стерео 48 кГц. Совместите начала всех выбранных файлов. Для отдельного ролика начало на 00:00:00:00, для склейки после вступления V04 на 00:00:20:00.

## Что сравнить с V07

В сравнении слева V07, справа V08. На общем тёмном фоне показаны лицо и волосы, с 2 с — кромка плеча, с 4,96 с — восстановленный глаз, с 8 с — клинок и пламя. В полном ролике подмигивание начинается на 6,50 с, эпизод с мечом — на 12,125 с. Проигрывайте с исходной скоростью.

## Если нужно заменить голос

1. Положите на V1 [чистое изображение](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Exports/V08/Yadviga_V08_Evil_Clean_26s.mp4). Оно совпадает с версией для просмотра и не содержит звуковых потоков.
2. На A2 положите [музыку с эффектами без речи](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V08/ME_V08_Music_FX.wav). Можно управлять их громкостью отдельно, если взять [музыку](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V08/A2_V08_Music.wav) и [эффекты](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V08/A3_V08_Effects.wav) вместо ME.
3. Включите [временный голос Ирины](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V08/A1_V08_Irina.wav) для репетиции. Первая фраза начинается через 0,24 с. Смех приходится на 24,65, 24,95 и 25,25 с.
4. Запишите голос диктора на свободную дорожку. Отключите A1 целиком, включая эхо и смех. Проверьте совпадение губ на крупных планах. Файл для просмотра уже содержит звук, его не нужно добавлять в монтаж.

Всё для переозвучки, кроме самого изображения, собрано в `Yadviga_V08_Audio_26s.zip`. При изменении темпа диктора может понадобиться новая разметка губ в [исходниках](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V08/voice.py).

## Если нужно менять изображение

Вместо чистого MP4 используйте четыре синхронных слоя. Распакуйте три ZIP вместе. Комплект 2 из инструкции разделён на 2A и 2B без перекодирования. Клипы V2–V4 имеют прямой альфа-канал, установите Normal и при необходимости Clip Attributes → Alpha Mode → Straight.

| Файл | Слой | Где лежит |
|---|---|---|
| [V1_V08_Lab.mp4](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V08/V1_V08_Lab.mp4) | Фон лаборатории | DaVinci 1 |
| V2_V08_Action.mov | Красные частицы за бронёй, огонь клинка, куб, интерфейс, роботы, город и Земля | DaVinci 2A |
| V3_V08_Yadviga.mov | Персонаж с панелью, новым клинком и гардой на прозрачности | DaVinci 1 |
| V4_V08_Light.mov | Искры, блики касания, вылет шара и обрыв сигнала | DaVinci 2B |

В `Yadviga_V08_DaVinci_1_Actor_Audio.zip` есть и все четыре WAV. В `Yadviga_V08_DaVinci_2A_Action.zip` лежит V2, в `Yadviga_V08_DaVinci_2B_Light.zip` — V4. Каждый архив содержит инструкцию. С 12,125 до 14,125 с можно отключить пламя и искры у лезвия на V2. Останутся меч на V3 и передний свет на V4. Вне этого интервала V2 содержит сюжетные элементы. Берите V2–V4 одной версии. Внутри V3 панель отделена от руки в коде. Она остаётся в кадре с Ядвигой при отключении V1 и V2.

В репозитории есть оба MP4, сравнение, подложка V1, WAV и [код сборки](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V08/README.txt). Большие MOV выданы в архивах. Восстановить их можно командой `bash render.sh --layers` из [Sources/V08](https://github.com/maxrus82gm-svg/promo-media_3DCOD/tree/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Sources/V08). [Контрольные суммы выданных файлов](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/Editing/V08/SHA256_V08.txt) и [результаты проверок](https://github.com/maxrus82gm-svg/promo-media_3DCOD/blob/b0fcb459f311650bce817704aa319187c1ff3bb1/Проекты/Ядвига/План.md#проверка-v08).
