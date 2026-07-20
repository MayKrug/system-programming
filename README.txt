Описание работы:

В файле my_func.c содержится реализация функции поиска файлов.
В файле lab1edkN3251.c содержится реализация функции обхода каталогов и main.

Makefile:

В Makefile есть цели all, clean, analyze, optim, test

	- analyze: компиляция программы с флагом -fanalyzer для статического анализа
	- optim: компиляция программы с флагом -O3
	- test: сборка программы и запуск тестов


Описание тестов:

1) Первый тест: ищем слово "пароль". Проверяется работа программы с символическими ссылками. Структура каталога test/test1:
test1/
├── backup
│   └── secret_backup.txt
├── docs
│   ├── public.txt
│   ├── secret.txt
│   └── subfolder
│       └── docs_link -> ../../docs
└── links
    ├── public_link.txt -> ../docs/public.txt
    └── secret_link.txt -> ../docs/secret.txt

6 directories, 5 files

2) Второй тест: ищем слово "secret". Проверяется работа программы с отказами в доступе. Структура каталога test/test2:
test2
├── noaccess  [error opening dir]
├── public
│   ├── not_so_public
│   │   └── very_secret.txt
│   └── secret.txt
├── public.txt
└── readonly
    └── secret.txt

5 directories, 4 files

Чтобы после распаковки архива с работой ограничения на права сохранялись, в Makefile были добавлены команды:
@chmod 000 ./test/test2/noaccess
@chmod 000 ./test/test2/public/not_so_public/very_secret.txt

3) Третий тест: ищем слово "secret". Проверяется работа программы с очень большим уровнем вложенности. Искомые файлы на каждом 10 уровне. Структура каталога test/test3:
	- Основная цепочка: 300 уровней
	- 302 directories, 61 files
	Вывод программы производится в файл test3_resalt.txt
	
	
4) Четвёртый тест: ищем слово "password". Проверяется работа программы, если искомого выражения нигде нет, при этом часть слова ("pass") есть. Структура каталога test/test4:
test4
├── config
│   ├── app.conf
│   ├── network.conf
│   └── settings.conf
├── data
│   ├── backup
│   ├── cache
│   │   └── cache.tmp
│   ├── numbers.csv
│   └── users.csv
├── documents
│   ├── february.txt
│   ├── january.txt
│   └── tasks.txt
├── logs
│   ├── app
│   │   └── user.log
│   └── system
│       ├── boot.log
│       └── syslog.txt
├── misc
│   ├── empty1.txt
│   ├── empty2.txt
│   ├── lines.txt
│   ├── note1.txt
│   ├── note2.txt
│   ├── note3.txt
│   ├── note4.txt
│   ├── note5.txt
│   ├── numbers.txt
│   ├── typo1.txt
│   ├── typo2.txt
│   └── typo3.txt
└── projects
    ├── project1
    │   ├── main.c
    │   └── README.md
    └── project2
        └── settings.ini

13 directories, 27 files

5) Пятый тест: ищем подстроку "пароль = 123". Проверяется работа программы с русскоязычными путями и поиск "сложных" подстрок с пробелами. При этом в каталогах есть схожие строки, только без пробелов и т. д., которые находиться не должны. Структура каталога test/test5:
test5
├── Бэкапы
│   └── Старые
│       └── backup.log
├── Документы
│   └── важное.txt
├── Загрузки
│   └── README.md
├── Конфиги
│   ├── все_настройки.txt
│   └── Сервер
│       └── config.ini
├── Музыка
│   └── playlist.m3u
├── Проекты
│   └── Важный_проект
│       └── settings.conf
├── Рабочий_стол
│   └── заметки.txt
├── Разное
│   └── Секретно
│       └── secret.txt
└── Фотки
    └── Отпуск
        └── описание.txt

15 directories, 10 files

