#include "website.hpp"

extern const uint8_t index_html_start[] asm("_binary_index_html_start");
extern const uint8_t index_html_end[] asm("_binary_index_html_end");

static esp_err_t hello_get_handler(httpd_req_t *req);

static esp_err_t button_handler(httpd_req_t *req);

static const httpd_uri_t websitefront = {
    .uri = "/",
    .method = HTTP_GET,
    .handler = hello_get_handler,
    .user_ctx = NULL
};

static const httpd_uri_t button_uri = {
    .uri = "/button",
    .method = HTTP_GET,
    .handler = button_handler,
    .user_ctx = NULL
};

httpd_handle_t start_webserver(){
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;

    if (httpd_start(&server, &config) == ESP_OK){
        httpd_register_uri_handler(server, &websitefront);
        httpd_register_uri_handler(server, &button_uri);
    }

    return server;
}

static esp_err_t hello_get_handler(httpd_req_t *req){
    const char *html = (const char *)index_html_start;

    size_t html_size = index_html_end - index_html_start;

    httpd_resp_set_type(req, "text/html");
    httpd_resp_send(req, html, html_size);

    return ESP_OK;
}

static esp_err_t button_handler(httpd_req_t *req)
{
    printf("Button was pressed!\n");

    httpd_resp_send(req, "OK", HTTPD_RESP_USE_STRLEN);

    return ESP_OK;
}