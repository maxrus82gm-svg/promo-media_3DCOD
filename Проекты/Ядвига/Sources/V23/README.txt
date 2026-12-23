Квант • V23 • Последние пять секунд звонка

В корне проекта «Ядвига» запустить в Bash одну из команд

    bash Sources/V23/build.sh output
    bash Sources/V23/build.sh --layers output-layers

Вторая команда дополнительно создаёт Resolve с PNG города, семью MOV (qtrle, ARGB Straight) и отдельными Battle и Shield. Эти временные материалы занимают около 436 МиБ. Их можно получить повторно, в Git хранятся исходники и готовые монтажные дорожки. В каталоге результата открыть Editing/V23/Show_V23.html. Путь для сборки должен отличаться от каталога исходников.

Сборка проверена на Linux. Нужны Bash, GNU coreutils, g++ с C++17 и OpenMP, libcairo.so.2, шрифты DejaVu Sans Regular и Bold, FFmpeg и ffprobe с libx264, libmp3lame и drawtext, Python 3.10+ с NumPy и SciPy. Сеть для сборки не нужна. Контрольные суммы опубликованного комплекта проверяются из корня проекта

    sha256sum -c Editing/V23/SHA256_V23.txt

Сохранять весь Sources/V23 и следующие файлы относительно корня проекта

    Sources/V17/City.png
    Sources/V17/scene.cpp
    Sources/V17/call.hpp
    Sources/V17/material.hpp
    Sources/V17/robot.hpp
    Sources/V17/space.hpp
    Sources/V19/voice.py
    Sources/V20/prepare.py
    Sources/V20/film.cpp
    Sources/V20/acting.inc
    Sources/V20/paint.inc
    Sources/V20/chase.hpp
    Sources/V20/Arena.wav
    Sources/V20/Sparks.wav
    Editing/V18/A2_Score_V18_7s5.wav
    Editing/V18/Kvant_V18_Call_4s.mp4
    Editing/V18/Yadviga_V18_Break_4s.mp4
    Exports/V20/Kvant_V20_20s.mp4
    Sources/V21/design.hpp
    Sources/V21/projection.hpp
    Sources/V21/hand.inc
    Sources/V21/gesture.inc
    Exports/V21/Kvant_V21_18s.mp4
    Sources/V22/prepare.py
    Sources/V22/projection.hpp
    Sources/V22/reach.inc
    Sources/V22/gesture.inc
    Sources/V22/surface.hpp
    Sources/V22/film.cpp
    Editing/V22/Show_V22.html
    Exports/V22/Kvant_V22_18s.mp4

prepare.py строит сцену V22 во временной папке и добавляет жест и отражённый свет. Предыдущие версии остаются без изменений. Время героя отсчитывается от начала ответа, 56–61 с. Жесты и мимика описаны в gesture.inc. Контакт разряда с защитой определён в shield.hpp. Разряды и защита позади персонажа. Цель первого выстрела над правым краем его шлема в кадре, второго — в центре после ухода героя. Рисунок щита закреплён в пространстве, обе волны идут по одной поверхности.

film.cpp принимает коэффициент сглаживания, режим и необязательные номера кадров от 0 до 119. После подготовки сцены, city.rgba и mouth.txt режим fixed выводит фигуру на зелёном с постоянным светом. Режим proof отдаёт для каждой позы четыре кадра RGBA подряд — штатный кадр, город с ударами, фигуру отдельно, фигуру с маршрутом. Порядок слоёв приведён в Editing/V23/README.md.

В mix.py используется готовый L0.wav. Запись сделана с голосом «Марат» Silero из V19 в исходной высоте. Чтобы получить новую запись, дополнительно нужны PyTorch и проверенная модель из V19. Команда для записи в отдельную существующую папку

    python3 Sources/V23/speak.py /путь/к/v5_cis_base.pt /путь/к/дублям

В mix.py начало исходного дубля на 1,125 с. При изменении слов или темпа поправить привязки губ, интервалы реплики в verify.py и лист ведущего. verify.py проверяет параметры, видеопакеты, сумму дорожек PCM, уровень реплики, стык с V22, траектории, перекрытия и файлы пульта. На других версиях кодеков контрольные суммы новой сборки могут отличаться от опубликованных.
