#include "native_ocr.h"
#include <cassert>
int main() {
    const auto result = aifm::native_ocr_image("missing-image.png", "eng");
    assert(!result.ok);
    assert(result.error == "ocr_image_decode_failed");
    return 0;
}
