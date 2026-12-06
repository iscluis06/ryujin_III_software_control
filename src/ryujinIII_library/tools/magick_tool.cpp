#include "tools/magick_tool.h"
#include <filesystem>
#include <vector>

#include "utils/safe_execute.h"

bool MagickTool::IsAvailable() { return SafeExecute("magick", {"--version"}, true); }

bool MagickTool::Transform(std::string file_path, std::string final_path) {
    std::string binary = "magick";
    std::vector<std::string> args{file_path,  "-coalesce",   "-dispose", "1",       "-resize",
                                  "320x240!", "-background", "black",    "-dither", "FloydSteinberg",
                                  "-remap",   "netscape:",   "-colors",  "64",      final_path};
    return SafeExecute(binary, args);
}
