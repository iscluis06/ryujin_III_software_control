#include "tools/magick_tool_jpeg.h"
#include <filesystem>
#include <vector>

#include "utils/safe_execute.h"

bool MagickToolJpeg::IsAvailable() { return SafeExecute("magick", {"--version"}, true); }

bool MagickToolJpeg::Transform(std::string file_path, std::string final_path) {
    std::string binary = "magick";
    std::vector<std::string> args{file_path, "-resize", "320x240!",  "-background",
                                  "white",   "-remap",  "netscape:", final_path};
    return SafeExecute(binary, args);
}
