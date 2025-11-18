# URLDownloaderPure

Консольное приложение для параллельной загрузки файлов по URL. Реализовано полностью на стандартной библиотеке C++17 без внешних зависимостей.

## Особенности

- ✅ **Полностью самостоятельная реализация** (без CURL/CPR)
- ✅ **Многопоточная загрузка** с настраиваемым количеством потоков
- ✅ **Безопасное именование файлов** с обработкой конфликтов
- ✅ **Логирование с миллисекундной точностью**
- ✅ **Кросс-платформенность** (Windows/Linux)
- ✅ **Архитектурная чистота** с разделением ответственности

## Архитектура
URLDownloaderPure/
├── Logger/ # Логирование с временными метками
│ ├── Logger.h
│ └── Logger.cpp
├── FileManager/ # Работа с файлами и директориями
│ ├── FileManager.h
│ └── FileManager.cpp
├── ThreadPool/ # Пул потоков для параллельной обработки
│ ├── ThreadPool.h
│ └── ThreadPool.cpp
├── HTTPClient/ # HTTP клиент (реализация на сокетах)
│ ├── HTTPClient.h
│ ├── HTTPClient.cpp
│ ├── Socket.h
│ ├── Socket.cpp
│ ├── URLParser.h
│ └── URLParser.cpp
└── main.cpp # Точка входа и парсинг аргументов



## Сборка

### Требования:
- Компилятор C++17 (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.15+

### Инструкция по сборке:

```bash
# Клонирование репозитория
git clone <repository-url>
cd URLDownloaderPure

# Создание папки сборки
mkdir build
cd build

# Конфигурация проекта
cmake ..

# Сборка (Windows)
cmake --build . --config Release

# Или (Linux/macOS)
make

Использование
URLDownloaderPure <urls_file> <output_directory> <thread_count>


Параметры:
urls_file - текстовый файл со списком URL (по одному на строку)

output_directory - директория для сохранения загруженных файлов

thread_count - количество параллельных потоков загрузки (1-999)

Примеры:
Базовое использование:
URLDownloaderPure urls.txt ./downloads 4

Тестирование:
URLDownloaderPure test_urls.txt test_downloads 3


Формат файла с URL (urls.txt):
http://example.com/file1.pdf
https://example.com/image.jpg
http://example.com/document.txt



Модули проекта
Logger
Временные метки с точностью до миллисекунд

Раздельные потоки для обычных сообщений и ошибок

Thread-safe реализация

FileManager
Создание директорий (включая вложенные)

Генерация безопасных имен файлов

Обработка конфликтов имен (file.txt, file(1).txt, file(2).txt)

Замена невалидных символов в именах файлов

ThreadPool
Пуллинг потоков для эффективного использования ресурсов

Очередь задач с приоритетами

Ожидание завершения всех задач

Thread-safe операции

HTTPClient
Самостоятельная реализация HTTP/1.1 клиента

Поддержка HTTP и HTTPS (базовая)

Парсинг HTTP заголовков

Извлечение имен файлов из Content-Disposition

Таймауты и обработка ошибок


Пример вывода
[2025-11-18 17:08:35.745] Program started
[2025-11-18 17:08:35.746] Input parameters:
[2025-11-18 17:08:35.746]   URLs file: test_urls.txt
[2025-11-18 17:08:35.746]   Output directory: downloads
[2025-11-18 17:08:35.746]   Thread count: 3
[2025-11-18 17:08:35.746] Testing FileManager...
[2025-11-18 17:08:35.747] Directory created successfully: downloads
[2025-11-18 17:08:36.071] Testing HTTPClient...
[2025-11-18 17:08:36.580] HTTP Response: 200 OK
[2025-11-18 17:08:36.580] Content-Length: 177
[2025-11-18 17:08:36.581] HTTP test file saved: downloads\http_test.json
[2025-11-18 17:08:36.581] Program finished successfully


Технические детали
Стандарт языка: C++17

Система сборки: CMake

Потокобезопасность: Да (все модули)

Лицензия: MIT