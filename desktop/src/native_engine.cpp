#include <iostream>
#include <string>
#include <filesystem>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <string>
#ifdef _WIN32
#include <windows.h>
#include <wincrypt.h>
#include <ncrypt.h>
#pragma comment(lib, "crypt32.lib")
#pragma comment(lib, "ncrypt.lib")
#endif
#include "native_archive.h"
#include "native_pdf.h"
#include "native_security.h"
#include "native_quarantine.h"
#include "native_document.h"
#include "native_search.h"
#include "native_knowledge.h"
#include "native_ocr.h"
#ifdef AI_FILE_MANAGER_NATIVE_ENGINES
#include <archive.h>
#include <mupdf/fitz.h>
#include <tesseract/baseapi.h>
#include <onnxruntime_cxx_api.h>
#endif

// Native engine process boundary. Feature implementations are linked here as
// C++ libraries; the process never starts an interpreter or executes scripts.
int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "native_engine_missing_operation\n";
        return 64;
    }
    const std::string operation = argv[1];
    if (operation == "engine-capabilities") {
        std::cout << "archive-inspect\narchive-create\narchive-extract\npdf-info\npdf-extract\npdf-merge\npdf-extract-pages\npdf-delete-pages\npdf-rotate\nconvert-pdf\nconvert-docx\nocr-image\nocr-pdf\npdf-fields\npdf-fill\npdf-redact\npdf-sign\ncertificate-diagnostics\nhardware-diagnostics\nsecurity-scan\nrisk-pdf\nrisk-office\nsecurity-quarantine\nextract-csv\nsearch-build\nsearch-query\nknowledge-build\nknowledge-ask\nai-analyze\n";
        return 0;
    }
    if (operation == "engine-diagnostics") {
        std::cout << "engine=ai-native-engine\nformat=1\narchive=available\npdf=available\n";
#ifdef AI_FILE_MANAGER_NATIVE_ENGINES
        fz_context* diagnostics_context = fz_new_context(nullptr, nullptr, FZ_STORE_DEFAULT);
        std::cout << "mupdf=" << (diagnostics_context ? "available" : "unavailable") << "\n";
        if (diagnostics_context) fz_drop_context(diagnostics_context);
        tesseract::TessBaseAPI diagnostics_ocr;
        const bool ocr_ready = diagnostics_ocr.Init(nullptr, "eng") == 0;
        std::cout << "tesseract_eng=" << (ocr_ready ? "available" : "missing-language-data") << "\n";
        if (ocr_ready) diagnostics_ocr.End();
        try { Ort::Env diagnostics_onnx(ORT_LOGGING_LEVEL_WARNING, "AIFileManagerDiagnostics"); std::cout << "onnxruntime=available\n"; }
        catch (...) { std::cout << "onnxruntime=unavailable\n"; }
#else
        std::cout << "mupdf=not-built\ntesseract_eng=not-built\nonnxruntime=not-built\n";
#endif
        return 0;
    }
    if (operation == "certificate-diagnostics") {
#ifdef _WIN32
        HCERTSTORE store = CertOpenSystemStoreW(nullptr, L"MY");
        if (!store) { std::cerr << "certificate_store_unavailable\n"; return 2; }
        PCCERT_CONTEXT cert = nullptr; int count = 0;
        while ((cert = CertEnumCertificatesInStore(store, cert)) != nullptr) {
            char subject[512]{}; CertNameToStrA(X509_ASN_ENCODING | PKCS_7_ASN_ENCODING, &cert->pCertInfo->Subject, CERT_X500_NAME_STR, subject, sizeof(subject));
            HCRYPTPROV_OR_NCRYPT_KEY_HANDLE key{}; DWORD key_spec = 0; BOOL caller_free = FALSE;
            const bool has_key = CryptAcquireCertificatePrivateKey(cert, 0, nullptr, &key, &key_spec, &caller_free) != FALSE;
            std::cout << "subject=" << subject << "\thas_private_key=" << (has_key ? "true" : "false") << "\n";
            if (has_key && caller_free) { if (key_spec == CERT_NCRYPT_KEY_SPEC) NCryptFreeObject(key); else CryptReleaseContext(static_cast<HCRYPTPROV>(key), 0); }
            ++count;
        }
        CertCloseStore(store, 0); std::cout << "count=" << count << "\n";
        return 0;
#else
        std::cout << "certificate_store=unsupported\n"; return 0;
#endif
    }
    if (operation == "hardware-diagnostics") {
#ifdef _WIN32
        SYSTEM_INFO info{}; GetNativeSystemInfo(&info); MEMORYSTATUSEX memory{}; memory.dwLength = sizeof(memory); GlobalMemoryStatusEx(&memory);
        std::cout << "architecture=" << (info.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM64 ? "arm64" : "x64-or-other") << "\n";
        std::cout << "logical_processors=" << info.dwNumberOfProcessors << "\n";
        std::cout << "memory_mb=" << (memory.ullTotalPhys / (1024ULL * 1024ULL)) << "\n";
#else
        std::cout << "hardware_diagnostics=windows-only\n";
#endif
        return 0;
    }
    if (operation == "archive-inspect" && argc >= 3) {
        const auto result = aifm::native_archive_inspect(argv[2]);
        std::cout << (result.ok ? "ok" : "error") << "\n";
        for (const auto& entry : result.entries) std::cout << entry << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "archive-create" && argc >= 4) {
        std::vector<std::filesystem::path> inputs;
        for (int i = 3; i < argc; ++i) inputs.emplace_back(argv[i]);
        const auto result = aifm::native_archive_create(inputs, argv[2]);
        return result.ok ? 0 : 2;
    }
    if (operation == "archive-extract" && argc >= 4) {
        const auto result = aifm::native_archive_extract(argv[2], argv[3]);
        return result.ok ? 0 : 2;
    }
    if (operation == "pdf-info" && argc >= 3) {
        const auto result = aifm::native_pdf_info(argv[2]);
        std::cout << (result.ok ? "ok" : "error") << "\n" << result.pages << "\n";
        if (!result.ok) std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "pdf-extract" && argc >= 4) {
        const auto result = aifm::native_pdf_extract(argv[2], argv[3]);
        if (result.ok) std::cout << result.text;
        if (!result.ok) std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "pdf-merge" && argc >= 4) {
        std::vector<std::filesystem::path> inputs;
        for (int i = 3; i < argc; ++i) inputs.emplace_back(argv[i]);
        const auto result = aifm::native_pdf_merge(inputs, argv[2]);
        if (!result.ok) std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "pdf-extract-pages" && argc >= 5) {
        std::vector<int> pages;
        try { for (int i = 4; i < argc; ++i) { size_t consumed = 0; const int page = std::stoi(argv[i], &consumed); if (consumed != std::string(argv[i]).size()) throw std::invalid_argument("page"); pages.push_back(page); } }
        catch (...) { std::cerr << "pdf_extract_invalid_page\n"; return 2; }
        const auto result = aifm::native_pdf_extract_pages(argv[2], argv[3], pages);
        if (!result.ok) std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "pdf-rotate" && argc >= 5) {
        int degrees = 0; try { size_t consumed = 0; degrees = std::stoi(argv[4], &consumed); if (consumed != std::string(argv[4]).size()) throw std::invalid_argument("degrees"); } catch (...) { std::cerr << "pdf_rotate_invalid_degrees\n"; return 2; }
        const auto result = aifm::native_pdf_rotate(argv[2], argv[3], degrees); if (!result.ok) std::cerr << result.error << "\n"; return result.ok ? 0 : 2;
    }
    if (operation == "pdf-delete-pages" && argc >= 5) {
        std::vector<int> pages; try { for (int i = 4; i < argc; ++i) { size_t consumed = 0; const int page = std::stoi(argv[i], &consumed); if (consumed != std::string(argv[i]).size()) throw std::invalid_argument("page"); pages.push_back(page); } } catch (...) { std::cerr << "pdf_delete_invalid_page\n"; return 2; }
        const auto result = aifm::native_pdf_delete_pages(argv[2], argv[3], pages); if (!result.ok) std::cerr << result.error << "\n"; return result.ok ? 0 : 2;
    }
    if (operation == "pdf-fields" && argc >= 3) {
        const auto result = aifm::native_pdf_fields(argv[2]);
        if (result.ok) std::cout << result.text; else std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "pdf-fill" && argc >= 5) {
        const auto result = aifm::native_pdf_fill(argv[2], argv[3], argv[4]);
        if (!result.ok) std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "pdf-redact" && argc >= 4) {
        std::vector<std::string> patterns; for (int i = 3; i < argc; ++i) patterns.emplace_back(argv[i]);
        const auto result = aifm::native_pdf_redact(argv[2], argv[3], patterns);
        if (!result.ok) std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "pdf-sign" && argc >= 6) {
        int page = 0;
        try { size_t consumed = 0; page = std::stoi(argv[5], &consumed); if (consumed != std::string(argv[5]).size()) throw std::invalid_argument("page"); }
        catch (...) { std::cerr << "pdf_sign_invalid_page\n"; return 2; }
        const auto result = aifm::native_pdf_sign(argv[2], argv[3], argv[4], page);
        if (!result.ok) std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "convert-pdf" && argc >= 4) {
        const auto result = aifm::native_pdf_convert(argv[2], argv[3]);
        if (!result.ok) std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "convert-docx" && argc >= 4) {
        std::string error; const bool ok = aifm::native_convert_docx_to_text(argv[2], argv[3], error);
        if (!ok) std::cerr << error << "\n";
        return ok ? 0 : 2;
    }
    if (operation == "ocr-image" && argc >= 3) {
        const auto language = argc >= 4 ? argv[3] : "eng";
        const auto result = aifm::native_ocr_image(argv[2], language);
        if (result.ok) std::cout << result.text; else std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "ocr-pdf" && argc >= 3) {
        const auto language = argc >= 4 ? argv[3] : "eng";
        const auto result = aifm::native_ocr_pdf(argv[2], language);
        if (result.ok) std::cout << result.text; else std::cerr << result.error << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "security-scan" && argc >= 3) {
        const auto result = aifm::native_security_scan(argv[2]);
        std::cout << (result.ok ? result.risk : "error") << "\n";
        for (const auto& reason : result.reasons) std::cout << reason << "\n";
        return result.ok ? 0 : 2;
    }
    if ((operation == "risk-pdf" || operation == "risk-office") && argc >= 3) {
        const auto result = aifm::native_security_scan(argv[2]);
        std::cout << (result.ok ? result.risk : "error") << "\n";
        for (const auto& reason : result.reasons) std::cout << reason << "\n";
        return result.ok ? 0 : 2;
    }
    if (operation == "security-quarantine" && argc >= 4) {
        std::filesystem::path output;
        const bool ok = aifm::native_quarantine_move(argv[2], argv[3], output);
        if (ok) std::cout << output.string() << "\n";
        return ok ? 0 : 2;
    }
    if (operation == "extract-csv" && argc >= 4) {
        return aifm::native_extract_csv(argv[2], argv[3]) ? 0 : 2;
    }
    if (operation == "search-build" && argc >= 4) { std::vector<std::filesystem::path> dirs; for(int i=3;i<argc;++i) dirs.emplace_back(argv[i]); return aifm::native_search_build(dirs,argv[2])?0:2; }
    if (operation == "search-query" && argc >= 4) { std::cout << aifm::native_search_query(argv[2],argv[3]); return 0; }
    if (operation == "knowledge-build" && argc >= 4) { std::vector<std::filesystem::path> files; for(int i=4;i<argc;++i) files.emplace_back(argv[i]); return aifm::native_knowledge_build(argv[2],files,argv[3])?0:2; }
    if (operation == "knowledge-ask" && argc >= 4) { std::cout << aifm::native_knowledge_ask(argv[2],argv[3]); return 0; }
    if (operation == "ai-analyze" && argc >= 4) {
        try { size_t consumed = 0; const auto sentences = std::stoul(argv[3], &consumed); if (consumed != std::string(argv[3]).size()) throw std::invalid_argument("sentences"); std::cout << aifm::native_ai_analyze(argv[2], static_cast<unsigned>(sentences)); return 0; }
        catch (...) { std::cerr << "ai_analyze_invalid_sentence_count\n"; return 2; }
    }
    const std::vector<std::string> pending{};
    if (std::find(pending.begin(), pending.end(), operation) != pending.end()) { std::cerr << "native_operation_engine_pending: " << operation << "\n"; return 78; }
    // Library initialization is intentionally kept in the native process. Each
    // operation will be implemented behind this boundary and returns a
    // structured result to the C++ desktop core.
#ifdef AI_FILE_MANAGER_NATIVE_ENGINES
    (void)archive_version_number();
    tesseract::TessBaseAPI ocr;
    Ort::Env ort(ORT_LOGGING_LEVEL_WARNING, "AIFileManager");
    (void)ocr; (void)ort;
#endif
    std::cerr << "native_engine_operation_not_implemented: " << operation << "\n";
    return 78;
}

