#include "native_pdf.h"
#include <cassert>
#include <vector>
#include <fstream>
#include <filesystem>
int main(){
    auto r=aifm::native_pdf_info("missing.pdf");
    assert(!r.ok);
    auto merge=aifm::native_pdf_merge({}, "merged.pdf");
    assert(!merge.ok && merge.error == "pdf_merge_no_inputs");
    auto same=aifm::native_pdf_merge({"same.pdf"}, "same.pdf");
    assert(!same.ok && same.error == "pdf_merge_output_matches_input");
    auto fields = aifm::native_pdf_fields("missing.pdf");
    assert(!fields.ok);
    const auto filled_path = std::filesystem::temp_directory_path() / "aifm-filled.pdf";
    { std::ofstream form(fields_path, std::ios::binary); form << "/T (email) /FT /Tx /V ()"; }
    auto filled = aifm::native_pdf_fill(fields_path, filled_path, R"({"email":"new@example.com"})");
    assert(filled.ok);
    std::filesystem::remove(fields_path); std::filesystem::remove(filled_path);
    auto redact = aifm::native_pdf_redact("missing.pdf", "redacted.pdf", {"secret"});
    assert(!redact.ok);
    auto sign = aifm::native_pdf_sign("missing.pdf", "signed.pdf", "tester", 1);
    assert(!sign.ok);
    auto convert = aifm::native_pdf_convert("missing.pdf", "converted.pdf");
    assert(!convert.ok);
    auto same_fill = aifm::native_pdf_fill("same.pdf", "same.pdf", R"({"x":"y"})");
    assert(!same_fill.ok && same_fill.error == "pdf_fill_output_matches_input");
    auto pages = aifm::native_pdf_extract_pages("missing.pdf", "pages.pdf", {1});
    assert(!pages.ok);
    auto rotate = aifm::native_pdf_rotate("missing.pdf", "rotated.pdf", 90);
    assert(!rotate.ok);
    auto deleted = aifm::native_pdf_delete_pages("missing.pdf", "deleted.pdf", {1});
    assert(!deleted.ok);
    return 0;
}
