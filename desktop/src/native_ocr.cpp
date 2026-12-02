#include "native_ocr.h"
#include <leptonica/allheaders.h>
#include <tesseract/baseapi.h>
#include <mupdf/fitz.h>
namespace aifm {
NativeOcrResult native_ocr_image(const std::filesystem::path& input, const std::string& language) {
    NativeOcrResult result;
    PIX* image = pixRead(input.string().c_str());
    if (!image) { result.error = "ocr_image_decode_failed"; return result; }
    tesseract::TessBaseAPI api;
    const char* lang = language.empty() ? "eng" : language.c_str();
    if (api.Init(nullptr, lang) != 0) { result.error = "ocr_language_data_unavailable"; pixDestroy(&image); return result; }
    api.SetImage(image);
    char* text = api.GetUTF8Text();
    if (!text) result.error = "ocr_engine_failed";
    else { result.ok = true; result.text.assign(text); delete[] text; }
    api.End(); pixDestroy(&image); return result;
}

NativeOcrResult native_ocr_pdf(const std::filesystem::path& input, const std::string& language) {
    NativeOcrResult result;
    fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED);
    if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx);
    fz_document* document = nullptr;
    tesseract::TessBaseAPI api;
    const char* lang = language.empty() ? "eng" : language.c_str();
    fz_try(ctx) {
        document = fz_open_document(ctx, input.string().c_str());
        if (api.Init(nullptr, lang) != 0) fz_throw(ctx, FZ_ERROR_GENERIC, "ocr_language_data_unavailable");
        const int pages = fz_count_pages(ctx, document);
        const fz_matrix matrix = fz_scale(2.0f, 2.0f);
        for (int page_number = 0; page_number < pages; ++page_number) {
            fz_page* page = fz_load_page(ctx, document, page_number);
            fz_pixmap* pixmap = fz_new_pixmap_from_page(ctx, page, matrix, fz_device_rgb(ctx), 0);
            api.SetImage(fz_pixmap_samples(ctx, pixmap), fz_pixmap_width(ctx, pixmap),
                         fz_pixmap_height(ctx, pixmap), 3, fz_pixmap_stride(ctx, pixmap));
            char* text = api.GetUTF8Text();
            result.text += "[page " + std::to_string(page_number + 1) + "]\n";
            if (text) { result.text += text; delete[] text; }
            result.text += "\n";
            fz_drop_pixmap(ctx, pixmap);
            fz_drop_page(ctx, page);
        }
        result.ok = true;
    } fz_catch(ctx) { result.error = fz_caught_message(ctx); }
    api.End();
    if (document) fz_drop_document(ctx, document);
    fz_drop_context(ctx);
    return result;
}
}
