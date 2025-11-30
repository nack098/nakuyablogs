#include "md4c/md4c.h"
#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#include "md4c/md4c-html.h"
#include "webview/webview.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

typedef struct {
    size_t size;
    char buf[];
} html_out_t;

static void append_html(const MD_CHAR *data, MD_SIZE chunk_size,
                        void *userdata) {
    html_out_t **out_ptr = (html_out_t **)userdata;
    html_out_t *out = *out_ptr;

    size_t new_size = out->size + chunk_size;

    out = realloc(out, sizeof(html_out_t) + new_size + 1);
    memcpy(out->buf + out->size, data, chunk_size);
    out->size = new_size;
    out->buf[out->size] = '\0';

    *out_ptr = out;
}

typedef struct {
    webview_t w;
    char *str;
} markdown_t;

char *json_escape(const char *s) {
    size_t len = 0;
    for (const char *p = s; *p; p++) {
        if (*p == '"' || *p == '\\')
            len += 2;
        else if (*p == '\n')
            len += 2;
        else
            len++;
    }
    char *out = malloc(len + 1);
    char *q = out;
    for (const char *p = s; *p; p++) {
        if (*p == '"') {
            *q++ = '\\';
            *q++ = '"';
        } else if (*p == '\\') {
            *q++ = '\\';
            *q++ = '\\';
        } else if (*p == '\n') {
            *q++ = '\\';
            *q++ = 'n';
        } else
            *q++ = *p;
    }
    *q = '\0';
    return out;
}

static char *unescape_input(const char *s) {
    size_t len = strlen(s);
    char *out = malloc(len + 1);
    size_t j = 0;

    for (size_t i = 0; i < len; i++, j++) {
        if (s[i] == '\\' && s[i + 1] == 'n') {
            out[j] = '\n';
            i++;
        } else {
            out[j] = s[i];
        }
    }
    out[j] = '\0';
    return out;
}

void compileMarkDown(const char *id, const char *req, void *arg) {
    markdown_t *md = (markdown_t *)arg;
    size_t len = strlen(req);

    if (len < 2) {
        webview_return(md->w, id, 1, "Invalid input");
        return;
    }

    html_out_t *out = malloc(sizeof(html_out_t) + 1);
    out->size = 0;
    out->buf[0] = '\0';

    char *raw = unescape_input(req);
    size_t markdown_size = strlen(raw) - 4;
    char *markdown = malloc(markdown_size + 1);
    memcpy(markdown, raw + 2, markdown_size);
    markdown[markdown_size] = '\0';

    OutputDebugString(markdown);

    md_html(markdown, markdown_size, append_html, &out,
            MD_DIALECT_GITHUB | MD_FLAG_LATEXMATHSPANS |
                MD_FLAG_HARD_SOFT_BREAKS,
            MD_HTML_FLAG_XHTML | MD_HTML_FLAG_DEBUG);

    char *escaped = json_escape(out->buf);
    size_t json_len = strlen(escaped) + 5;
    char *json = malloc(json_len);
    sprintf(json, "[\"%s\"]", escaped);
    webview_return(md->w, id, 0, json);
    free(markdown);
    free(json);
    free(escaped);
}

void printToDebug(const char *id, const char *req, void *arg) {
    markdown_t *md = (markdown_t *)arg;

    OutputDebugString(req);
    webview_return(md->w, id, 0, NULL);
}

#ifdef _WIN32
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR lpCmdLine,
                   int nCmdShow) {
    (void)hInst;
    (void)hPrevInst;
    (void)lpCmdLine;
    (void)nCmdShow;
#else
int main(void) {
#endif

    FILE *file = fopen("./dist/index.html", "rb");
    if (!file) {
        perror("Failed to open index.html");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t filesize = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = malloc(filesize + 1);
    if (!buffer) {
        perror("Memory Allocation Failed!");
        return 1;
    }

    fread(buffer, 1, filesize, file);
    buffer[filesize] = '\0';

    webview_t w = webview_create(0, NULL);
    webview_set_title(w, "cms");
    webview_set_size(w, SCREEN_WIDTH, SCREEN_HEIGHT, WEBVIEW_HINT_NONE);

    markdown_t context = {.w = w, .str = "\0"};

    webview_bind(w, "compileMarkDown", compileMarkDown, &context);
    webview_bind(w, "printToDebug", printToDebug, &context);

    webview_set_html(w, buffer);
    webview_run(w);

    webview_destroy(w);
    free(buffer);
    fclose(file);
    return 0;
}
