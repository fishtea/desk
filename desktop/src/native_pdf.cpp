#include "native_pdf.h"
#include <mupdf/fitz.h>
#include <mupdf/pdf.h>
#include <mupdf/pdf/annot.h>
#include <mupdf/pdf/page.h>
#include <fstream>
#include <regex>
#include <algorithm>
#include <system_error>
namespace aifm {
static bool same_pdf_path(const std::filesystem::path& input, const std::filesystem::path& output) {
    std::error_code ec; const auto a = std::filesystem::weakly_canonical(input, ec); ec.clear(); const auto b = std::filesystem::weakly_canonical(output, ec); return !ec && a == b;
}
NativePdfInfo native_pdf_info(const std::filesystem::path& input) {
    NativePdfInfo result; fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED);
    if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx); fz_document* doc = nullptr;
    fz_try(ctx) {
        doc = fz_open_document(ctx, input.string().c_str());
        result.pages = fz_count_pages(ctx, doc); result.ok = true;
    } fz_catch(ctx) { result.error = fz_caught_message(ctx); }
    if (doc) fz_drop_document(ctx, doc); fz_drop_context(ctx); return result;
}
NativePdfExtract native_pdf_extract(const std::filesystem::path& input, const std::string& query) {
    NativePdfExtract result; fz_context* ctx=fz_new_context(nullptr,nullptr,FZ_STORE_UNLIMITED); if(!ctx){result.error="pdf_context_create_failed";return result;} fz_register_document_handlers(ctx); fz_document* doc=nullptr;
    fz_try(ctx){ doc=fz_open_document(ctx,input.string().c_str()); const int pages=fz_count_pages(ctx,doc); for(int n=0;n<pages;++n){ fz_page* page=fz_load_page(ctx,doc,n); fz_stext_page* text_page=fz_new_stext_page_from_page(ctx,page,nullptr); std::string page_text; for(fz_stext_block* block=text_page->first_block;block;block=block->next){ if(block->type!=FZ_STEXT_BLOCK_TEXT) continue; for(fz_stext_line* line=block->u.t.first_line;line;line=line->next){ for(fz_stext_char* ch=line->first_char;ch;ch=ch->next){ char utf8[8]{}; const int len=fz_runetochar(utf8,ch->c); page_text.append(utf8,len); } page_text += '\n'; } } if(query.empty()||page_text.find(query)!=std::string::npos){ result.text += "[page "+std::to_string(n+1)+"]\n"+page_text+"\n"; } fz_drop_stext_page(ctx,text_page); fz_drop_page(ctx,page); } result.ok=true; } fz_catch(ctx){result.error=fz_caught_message(ctx);} if(doc)fz_drop_document(ctx,doc); fz_drop_context(ctx); return result;
}

NativePdfOperation native_pdf_merge(const std::vector<std::filesystem::path>& inputs,
                                    const std::filesystem::path& output) {
    NativePdfOperation result;
    if (inputs.empty()) { result.error = "pdf_merge_no_inputs"; return result; }
    std::error_code path_error;
    const auto normalized_output = std::filesystem::weakly_canonical(output, path_error);
    for (const auto& input : inputs) {
        const auto normalized_input = std::filesystem::weakly_canonical(input, path_error);
        if (!path_error && normalized_input == normalized_output) {
            result.error = "pdf_merge_output_matches_input";
            return result;
        }
    }
    fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED);
    if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx);
    std::error_code fs_error;
    const auto parent = output.parent_path();
    if (!parent.empty()) std::filesystem::create_directories(parent, fs_error);
    if (fs_error) { result.error = "pdf_merge_output_directory_failed"; fz_drop_context(ctx); return result; }
    const auto temporary = output.string() + ".aifm-partial";
    std::filesystem::remove(temporary, fs_error);
    pdf_document* destination = nullptr;
    std::vector<pdf_document*> sources;
    fz_try(ctx) {
        destination = pdf_create_document(ctx);
        for (const auto& input : inputs) {
            pdf_document* source = pdf_open_document(ctx, input.string().c_str());
            const int pages = pdf_count_pages(ctx, source);
            for (int page = 0; page < pages; ++page)
                pdf_graft_page(ctx, destination, -1, source, page);
            sources.push_back(source);
        }
        pdf_write_options options{};
        pdf_save_document(ctx, destination, temporary.c_str(), &options);
        pdf_drop_document(ctx, destination);
        destination = nullptr;
        for (auto* source : sources) pdf_drop_document(ctx, source);
        sources.clear();
        std::filesystem::remove(output, fs_error);
        std::filesystem::rename(temporary, output, fs_error);
        if (fs_error) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_merge_commit_failed");
        result.ok = true;
    } fz_catch(ctx) {
        result.error = fz_caught_message(ctx);
        std::filesystem::remove(temporary, fs_error);
    }
    for (auto* source : sources) pdf_drop_document(ctx, source);
    if (destination) pdf_drop_document(ctx, destination);
    fz_drop_context(ctx);
    return result;
}

NativePdfFields native_pdf_fields(const std::filesystem::path& input) {
    NativePdfFields result;
    fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED);
    if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx); pdf_document* doc = nullptr;
    fz_try(ctx) {
        doc = pdf_open_document(ctx, input.string().c_str());
        const int pages = pdf_count_pages(ctx, doc);
        for (int page_number = 0; page_number < pages; ++page_number) {
            pdf_page* page = pdf_load_page(ctx, doc, page_number);
            for (pdf_annot* annot = pdf_first_annot(ctx, page); annot; annot = pdf_next_annot(ctx, annot)) {
                if (pdf_annot_type(ctx, annot) != PDF_ANNOT_WIDGET) continue;
                const char* label = pdf_annot_field_label(ctx, annot);
                const char* value = pdf_annot_field_value(ctx, annot);
                const char* type = pdf_string_from_annot_type(ctx, pdf_annot_type(ctx, annot));
                result.text += "page=" + std::to_string(page_number + 1) + "\tname=" + (label ? label : "") + "\ttype=" + (type ? type : "widget") + "\tvalue=" + (value ? value : "") + "\n";
            }
            pdf_drop_page(ctx, page);
        }
        result.ok = true;
    } fz_catch(ctx) { result.error = fz_caught_message(ctx); }
    if (doc) pdf_drop_document(ctx, doc); fz_drop_context(ctx);
    return result;
}

NativePdfOperation native_pdf_fill(const std::filesystem::path& input,
                                   const std::filesystem::path& output,
                                   const std::string& values_json) {
    NativePdfOperation result; if (same_pdf_path(input, output)) { result.error = "pdf_fill_output_matches_input"; return result; }
    const std::regex pair(R"REGEX("([^"\\]+)"\s*:\s*"((?:\\.|[^"\\])*)")REGEX");
    std::vector<std::pair<std::string, std::string>> values;
    for (std::sregex_iterator it(values_json.begin(), values_json.end(), pair), end; it != end; ++it) {
        const std::string name = (*it)[1].str();
        std::string value = (*it)[2].str();
        std::string unescaped;
        for (size_t i = 0; i < value.size(); ++i) {
            if (value[i] == '\\' && i + 1 < value.size()) ++i;
            unescaped.push_back(value[i]);
        }
        values.emplace_back(name, unescaped);
    }
    if (values.empty()) { result.error = "pdf_fill_invalid_values_json"; return result; }
    fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED); if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx); pdf_document* doc = nullptr; std::error_code ec; const auto temporary = output.string() + ".aifm-partial";
    fz_try(ctx) {
        doc = pdf_open_document(ctx, input.string().c_str()); bool changed = false; const int pages = pdf_count_pages(ctx, doc);
        for (int page_number = 0; page_number < pages; ++page_number) {
            pdf_page* page = pdf_load_page(ctx, doc, page_number);
            for (pdf_annot* annot = pdf_first_annot(ctx, page); annot; annot = pdf_next_annot(ctx, annot)) {
                if (pdf_annot_type(ctx, annot) != PDF_ANNOT_WIDGET) continue;
                const char* label = pdf_annot_field_label(ctx, annot); if (!label) continue;
                for (const auto& value : values) if (value.first == label) { if (pdf_set_annot_field_value(ctx, doc, annot, value.second.c_str(), 0)) changed = true; pdf_update_annot(ctx, annot); }
            }
            pdf_update_page(ctx, page); pdf_drop_page(ctx, page);
        }
        if (!changed) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_fill_fields_not_found");
        pdf_write_options options{}; pdf_save_document(ctx, doc, temporary.c_str(), &options); pdf_drop_document(ctx, doc); doc = nullptr;
        std::filesystem::remove(output, ec); std::filesystem::rename(temporary, output, ec); if (ec) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_fill_commit_failed"); result.ok = true;
    } fz_catch(ctx) { result.error = fz_caught_message(ctx); std::filesystem::remove(temporary, ec); }
    if (doc) pdf_drop_document(ctx, doc); fz_drop_context(ctx); return result;
}

NativePdfOperation native_pdf_redact(const std::filesystem::path& input,
                                     const std::filesystem::path& output,
                                     const std::vector<std::string>& patterns) {
    NativePdfOperation result; if (same_pdf_path(input, output)) { result.error = "pdf_redact_output_matches_input"; return result; }
    if (patterns.empty()) { result.error = "pdf_redact_no_patterns"; return result; }
    fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED);
    if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx);
    pdf_document* doc = nullptr;
    const auto temporary = output.string() + ".aifm-partial";
    std::error_code ec;
    try { std::filesystem::remove(temporary, ec); } catch (...) {}
    fz_try(ctx) {
        doc = pdf_open_document(ctx, input.string().c_str());
        const int pages = pdf_count_pages(ctx, doc);
        pdf_redact_options options{}; options.black_boxes = 1; options.image_method = 0; options.line_art = 0; options.text = 1;
        bool found = false;
        for (int page_number = 0; page_number < pages; ++page_number) {
            pdf_page* page = pdf_load_page(ctx, doc, page_number);
            fz_stext_page* text = fz_new_stext_page_from_page(ctx, page, nullptr);
            bool page_found = false;
            for (const auto& pattern : patterns) {
                if (pattern.empty()) continue;
                int marks[128]{}; fz_quad quads[128]{};
                const int count = fz_search_stext_page(ctx, text, pattern.c_str(), marks, quads, 128);
                for (int i = 0; i < count; ++i) {
                    const auto& q = quads[i];
                    fz_rect rect{std::min({q.ul.x, q.ur.x, q.ll.x, q.lr.x}), std::min({q.ul.y, q.ur.y, q.ll.y, q.lr.y}), std::max({q.ul.x, q.ur.x, q.ll.x, q.lr.x}), std::max({q.ul.y, q.ur.y, q.ll.y, q.lr.y})};
                    pdf_annot* annot = pdf_create_annot(ctx, page, PDF_ANNOT_REDACT);
                    pdf_set_annot_rect(ctx, annot, rect); pdf_set_annot_quad_points(ctx, annot, 1, &q); pdf_update_annot(ctx, annot); found = true; page_found = true;
                }
            }
            if (page_found) pdf_redact_page(ctx, doc, page, &options);
            fz_drop_stext_page(ctx, text); pdf_drop_page(ctx, page);
        }
        if (!found) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_redact_patterns_not_found");
        pdf_write_options write_options{}; pdf_save_document(ctx, doc, temporary.c_str(), &write_options);
        pdf_drop_document(ctx, doc); doc = nullptr;
        std::filesystem::remove(output, ec); std::filesystem::rename(temporary, output, ec);
        if (ec) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_redact_commit_failed");
        result.ok = true;
    } fz_catch(ctx) { result.error = fz_caught_message(ctx); std::filesystem::remove(temporary, ec); }
    if (doc) pdf_drop_document(ctx, doc); fz_drop_context(ctx); return result;
}

NativePdfOperation native_pdf_sign(const std::filesystem::path& input,
                                   const std::filesystem::path& output,
                                   const std::string& signer,
                                   int page_number) {
    NativePdfOperation result; if (same_pdf_path(input, output)) { result.error = "pdf_sign_output_matches_input"; return result; }
    if (signer.empty()) { result.error = "pdf_sign_empty_signer"; return result; }
    fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED);
    if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx); pdf_document* doc = nullptr; std::error_code ec;
    const auto temporary = output.string() + ".aifm-partial";
    fz_try(ctx) {
        doc = pdf_open_document(ctx, input.string().c_str());
        const int pages = pdf_count_pages(ctx, doc);
        if (page_number < 1 || page_number > pages) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_sign_page_out_of_range");
        pdf_page* page = pdf_load_page(ctx, doc, page_number - 1);
        pdf_annot* annotation = pdf_create_annot(ctx, page, PDF_ANNOT_FREE_TEXT);
        const fz_rect rect{36, 36, 260, 82};
        pdf_set_annot_rect(ctx, annotation, rect);
        const std::string contents = "Signed by: " + signer;
        pdf_set_annot_contents(ctx, annotation, contents.c_str());
        pdf_update_annot(ctx, annotation); pdf_drop_page(ctx, page);
        pdf_write_options options{}; pdf_save_document(ctx, doc, temporary.c_str(), &options);
        pdf_drop_document(ctx, doc); doc = nullptr;
        std::filesystem::remove(output, ec); std::filesystem::rename(temporary, output, ec);
        if (ec) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_sign_commit_failed");
        result.ok = true;
    } fz_catch(ctx) { result.error = fz_caught_message(ctx); std::filesystem::remove(temporary, ec); }
    if (doc) pdf_drop_document(ctx, doc); fz_drop_context(ctx); return result;
}

NativePdfOperation native_pdf_convert(const std::filesystem::path& input,
                                      const std::filesystem::path& output) {
    NativePdfOperation result; if (same_pdf_path(input, output)) { result.error = "pdf_convert_output_matches_input"; return result; } fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED);
    if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx); pdf_document* doc = nullptr; std::error_code ec;
    const auto temporary = output.string() + ".aifm-partial";
    fz_try(ctx) {
        doc = pdf_open_document(ctx, input.string().c_str());
        pdf_write_options options{}; options.do_garbage = 1; options.do_compress = 1; options.do_clean = 1;
        pdf_save_document(ctx, doc, temporary.c_str(), &options); pdf_drop_document(ctx, doc); doc = nullptr;
        std::filesystem::remove(output, ec); std::filesystem::rename(temporary, output, ec);
        if (ec) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_convert_commit_failed");
        result.ok = true;
    } fz_catch(ctx) { result.error = fz_caught_message(ctx); std::filesystem::remove(temporary, ec); }
    if (doc) pdf_drop_document(ctx, doc); fz_drop_context(ctx); return result;
}

NativePdfOperation native_pdf_extract_pages(const std::filesystem::path& input,
                                            const std::filesystem::path& output,
                                            const std::vector<int>& pages) {
    NativePdfOperation result; if (same_pdf_path(input, output)) { result.error = "pdf_extract_output_matches_input"; return result; } if (pages.empty()) { result.error = "pdf_extract_no_pages"; return result; }
    fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED); if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx); pdf_document* source = nullptr; pdf_document* destination = nullptr; std::error_code ec; const auto temporary = output.string() + ".aifm-partial";
    fz_try(ctx) {
        source = pdf_open_document(ctx, input.string().c_str()); const int count = pdf_count_pages(ctx, source); destination = pdf_create_document(ctx);
        for (const int page_number : pages) { if (page_number < 1 || page_number > count) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_extract_page_out_of_range"); pdf_graft_page(ctx, destination, -1, source, page_number - 1); }
        pdf_write_options options{}; pdf_save_document(ctx, destination, temporary.c_str(), &options); pdf_drop_document(ctx, destination); destination = nullptr; pdf_drop_document(ctx, source); source = nullptr;
        std::filesystem::remove(output, ec); std::filesystem::rename(temporary, output, ec); if (ec) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_extract_commit_failed"); result.ok = true;
    } fz_catch(ctx) { result.error = fz_caught_message(ctx); std::filesystem::remove(temporary, ec); }
    if (destination) pdf_drop_document(ctx, destination); if (source) pdf_drop_document(ctx, source); fz_drop_context(ctx); return result;
}

NativePdfOperation native_pdf_rotate(const std::filesystem::path& input,
                                     const std::filesystem::path& output,
                                     int degrees) {
    NativePdfOperation result; if (same_pdf_path(input, output)) { result.error = "pdf_rotate_output_matches_input"; return result; } if (degrees % 90 != 0) { result.error = "pdf_rotate_invalid_degrees"; return result; }
    degrees = ((degrees % 360) + 360) % 360; fz_context* ctx = fz_new_context(nullptr, nullptr, FZ_STORE_UNLIMITED); if (!ctx) { result.error = "pdf_context_create_failed"; return result; }
    fz_register_document_handlers(ctx); pdf_document* doc = nullptr; std::error_code ec; const auto temporary = output.string() + ".aifm-partial";
    fz_try(ctx) {
        doc = pdf_open_document(ctx, input.string().c_str()); const int pages = pdf_count_pages(ctx, doc);
        for (int i = 0; i < pages; ++i) { pdf_obj* page = pdf_lookup_page_obj(ctx, doc, i); pdf_dict_put_int(ctx, page, PDF_NAME(Rotate), degrees); }
        pdf_write_options options{}; pdf_save_document(ctx, doc, temporary.c_str(), &options); pdf_drop_document(ctx, doc); doc = nullptr; std::filesystem::remove(output, ec); std::filesystem::rename(temporary, output, ec); if (ec) fz_throw(ctx, FZ_ERROR_GENERIC, "pdf_rotate_commit_failed"); result.ok = true;
    } fz_catch(ctx) { result.error = fz_caught_message(ctx); std::filesystem::remove(temporary, ec); }
    if (doc) pdf_drop_document(ctx, doc); fz_drop_context(ctx); return result;
}

NativePdfOperation native_pdf_delete_pages(const std::filesystem::path& input,
                                           const std::filesystem::path& output,
                                           const std::vector<int>& pages) {
    NativePdfOperation result; const auto info = native_pdf_info(input); if (!info.ok) { result.error = info.error; return result; }
    std::vector<bool> remove(static_cast<size_t>(info.pages) + 1, false);
    for (const int page : pages) { if (page < 1 || page > info.pages) { result.error = "pdf_delete_page_out_of_range"; return result; } remove[static_cast<size_t>(page)] = true; }
    std::vector<int> keep; for (int page = 1; page <= info.pages; ++page) if (!remove[static_cast<size_t>(page)]) keep.push_back(page);
    if (keep.empty()) { result.error = "pdf_delete_all_pages"; return result; }
    return native_pdf_extract_pages(input, output, keep);
}
}

