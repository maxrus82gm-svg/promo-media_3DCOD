Квант • V24 • Непрерывный план от конверта до щита

В корне проекта «Ядвига» запустить в Bash одну из команд

    bash Sources/V24/build.sh output
    bash Sources/V24/build.sh --layers output-layers

Вторая команда дополнительно создаёт Resolve с PNG города, восемью MOV (qtrle, ARGB Straight) и отдельными Battle и Action. Эти временные материалы занимают около 1,6 ГиБ. Их можно получить повторно, в Git хранятся исходники и готовые монтажные дорожки. В каталоге результата открыть Editing/V24/Show_V24.html. Путь для сборки должен отличаться от каталога исходников.

Сборка проверена на Linux. Нужны Bash, GNU coreutils, g++ с C++17 и OpenMP, libcairo.so.2, шрифты DejaVu Sans Regular и Bold, FFmpeg и ffprobe с libx264, libmp3lame и drawtext, Python 3.10+ с NumPy и SciPy. Сеть для сборки не нужна. Контрольные суммы опубликованного комплекта проверяются из корня проекта

    sha256sum -c Editing/V24/SHA256_V24.txt

Сохранять весь Sources/V24 и следующие файлы относительно корня проекта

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
    Sources/V22/mix.py
    Sources/V22/L0.wav
    Sources/V22/L1.wav
    Sources/V22/L2.wav
    Sources/V22/L3.wav
    Sources/V22/L4.wav
    Sources/V22/L5.wav
    Sources/V22/L6.wav
    Sources/V23/prepare.py
    Sources/V23/film.cpp
    Sources/V23/gesture.inc
    Sources/V23/shield.hpp
    Sources/V23/L0.wav
    Sources/V23/mix.py
    Editing/V23/Show_V23.html

Для показа достаточно результата сборки, в нём проигрываются только V18, V20, V21 и V24.

prepare.py во временном каталоге строит общий риг из V22 и V23. Время идёт от момента ответа, с 38 до 60 с. В film.cpp одна камера и одно изображение города. Дым и движение вдалеке продолжаются. Время выстрелов отсчитывается от кадра 416. Квант доигрывает прощальный взмах и пригибается. Кадры 427 и 515 — попадания. В кадрах 516–527 над башнями уходит влево ещё один заряд. В сцене два контакта со щитом.

Слои снизу вверх приведены в Editing/V24/README.md. Режим fixed программы film выводит фигуру на зелёном при постоянном освещении. В режиме proof для каждой позы подряд идут готовый кадр, город с эффектами и проекцией без Кванта, фигура на зелёном и та же фигура с предметом. Первым аргументом указать коэффициент сглаживания 1 или 2, вторым режим, далее номера кадров от 0 до 527. На вход нужны подготовленные city.rgba и mouth.txt.

mix.py пересобирает обе группы дорожек из исходных записей, раздельно суммирует музыку, голос и эффекты. Слово «Удачи!» заканчивается до первого удара. Последняя реплика начинается примерно на 18,49 с. Для новой записи использовать настройки V19. При изменении слов или темпа обновить привязки губ и метки в исходном микшере, verify.py и листе ведущего.

verify.py проверяет видеопакеты, параметры, реплики и уровень голоса, сумму PCM, траектории, перекрытия, экран шлюза, стык с V21 и список файлов пульта. На других версиях кодеков контрольные суммы новой сборки могут отличаться.
