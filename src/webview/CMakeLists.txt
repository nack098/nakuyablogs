add_executable(cms_app WIN32)
target_sources(cms_app PRIVATE main.c)
target_link_libraries(cms_app PRIVATE webview::core_static md4c-html)
