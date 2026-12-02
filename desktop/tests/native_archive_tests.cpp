#include "native_archive.h"
#include <cassert>
#include <filesystem>
#include <fstream>
int main() {
    using namespace aifm; const auto root=std::filesystem::temp_directory_path()/"aifm-native-archive"; std::filesystem::remove_all(root); std::filesystem::create_directories(root); std::ofstream(root/"one.txt")<<"native";
    const auto zip=root/"data.zip"; auto made=native_archive_create({root/"one.txt"},zip); assert(made.ok); auto info=native_archive_inspect(zip); assert(info.ok && info.entries.size()==1); auto out=root/"out"; auto extracted=native_archive_extract(zip,out); assert(extracted.ok && std::filesystem::exists(out/"one.txt"));
    auto no_inputs = native_archive_create({}, root / "empty.zip"); assert(!no_inputs.ok);
    auto same_output = native_archive_create({root / "one.txt"}, root / "one.txt"); assert(!same_output.ok);
    auto existing_extract = native_archive_extract(zip, out); assert(!existing_extract.ok && existing_extract.error == "archive_output_exists");
    std::filesystem::remove_all(root); return 0;
}
