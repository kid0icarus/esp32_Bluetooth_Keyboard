idf_component_register(
    SRCS "website.cpp"
    INCLUDE_DIRS "."
    EMBED_FILES "web/index.html"
    REQUIRES esp_wifi esp_http_server
)