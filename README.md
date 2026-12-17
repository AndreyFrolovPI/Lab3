# ТиМП. Лабораторная работа № 3
В Gronsfeld/testModAlphaCipher.cpp находятся 27 тестов.
В RouteCipher/testRouteCipher.cpp находится 21 тест.
В каждом файле есть своя функция main для запуска UnitTest++.
Makefile собирает каждый тест отдельно от основной программы.

| Команда | Действие |
| --- | --- |
| `make` | Собрать обе программы без подключения UnitTest++ |
| `make tests` | Собрать оба тестовых исполняемых файла |
| `make test` | Собрать и запустить обе группы тестов |
| `make test_gronsfeld && ./test_gronsfeld` | Проверить только modAlphaCipher |
| `make test_route && ./test_route` | Проверить только RouteCipher |
| `make clean` | Удалить результаты сборки |
