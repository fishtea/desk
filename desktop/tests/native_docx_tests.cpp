#include "native_document.h"
#include <cassert>
#include <filesystem>
int main() {
    std::string error;
    const auto missing = aifm::native_convert_docx_to_text("missing.docx", "out.txt", error);
    assert(!missing && !error.empty());
    error.clear();
    const auto unsupported = aifm::native_convert_docx_to_text("missing.docx", "out.pdf", error);
    assert(!unsupported && error == "docx_conversion_target_unsupported_use_txt");
    return 0;
}
