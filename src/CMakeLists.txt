# Добавляем исходные файлы
add_executable(URLDownloaderPure
    main.cpp
    Logger/Logger.cpp
    FileManager/FileManager.cpp
    ThreadPool/ThreadPool.cpp
    HTTPClient/URLParser.cpp
    HTTPClient/Socket.cpp
    HTTPClient/HTTPClient.cpp
)

# Настройка включения заголовков
target_include_directories(URLDownloaderPure PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Кросс-платформенные библиотеки
if(WIN32)
    target_link_libraries(URLDownloaderPure ${WINSOCK_LIBRARIES})
else()
    target_link_libraries(URLDownloaderPure ${PTHREAD_LIB})
endif()