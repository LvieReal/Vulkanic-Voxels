#include "core/CommandLine.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace vv::core {

namespace {

bool envFlagEnabled(const char* name) {
  const char* value = std::getenv(name);
  return value != nullptr && (std::strcmp(value, "1") == 0 || std::strcmp(value, "true") == 0 || std::strcmp(value, "on") == 0 || std::strcmp(value, "yes") == 0);
}

const char* const kPresentModes[] = {"immediate", "mailbox", "fifo"};
const char* const kPlatforms[] = {"auto", "x11", "wayland", "null", "cocoa", "win32"};

bool oneOf(const std::string& value, const char* const* allowed, std::size_t count) {
  for (std::size_t index = 0; index < count; ++index) {
    if (value == allowed[index]) {
      return true;
    }
  }
  return false;
}

std::string joinList(const char* const* items, std::size_t count) {
  std::string out;
  for (std::size_t index = 0; index < count; ++index) {
    if (index != 0) {
      out += ", ";
    }
    out += items[index];
  }
  return out;
}

} // namespace

GameOptions optionsFromEnvironment() {
  GameOptions options;
  options.rayTracedShadows = envFlagEnabled("VV_RAY_TRACED_SHADOWS");
  options.farLod = envFlagEnabled("VV_FAR_LOD");
  options.validation = std::getenv("VV_VALIDATION") != nullptr;
  if (const char* value = std::getenv("VV_PERF")) {
    options.perf = std::strcmp(value, "0") != 0;
  }
  options.debugTerm = std::getenv("VV_DEBUG_TERM") != nullptr;
  if (const char* value = std::getenv("VV_DEBUG_HOLE")) {
    options.debugHole = value;
  }
  if (const char* value = std::getenv("VV_PRESENT")) {
    options.present = value;
  }
  if (const char* value = std::getenv("VV_PLATFORM")) {
    options.platform = value;
  }
  return options;
}

CommandLineResult parseCommandLine(const std::vector<std::string>& arguments) {
  CommandLineResult result;
  GameOptions& options = result.options;
  options = optionsFromEnvironment();
  const auto valueFor = [&arguments](std::size_t& index, std::string& out, std::string& error) {
    if (index + 1 >= arguments.size()) {
      error = "option '" + arguments[index] + "' needs a value";
      return false;
    }
    out = arguments[++index];
    return true;
  };
  for (std::size_t index = 0; index < arguments.size(); ++index) {
    const std::string& argument = arguments[index];
    if (argument == "--help" || argument == "-h") {
      options.help = true;
    } else if (argument == "--ray-traced-shadows") {
      options.rayTracedShadows = true;
    } else if (argument == "--no-ray-traced-shadows") {
      options.rayTracedShadows = false;
    } else if (argument == "--far-lod") {
      options.farLod = true;
    } else if (argument == "--no-far-lod") {
      options.farLod = false;
    } else if (argument == "--validation") {
      options.validation = true;
    } else if (argument == "--no-validation") {
      options.validation = false;
    } else if (argument == "--perf") {
      options.perf = true;
    } else if (argument == "--no-perf") {
      options.perf = false;
    } else if (argument == "--debug-term") {
      options.debugTerm = true;
    } else if (argument == "--no-debug-term") {
      options.debugTerm = false;
    } else if (argument == "--present") {
      std::string value;
      if (!valueFor(index, value, result.error)) {
        return result;
      }
      if (value == "uncapped") {
        value = "immediate";
      }
      if (!oneOf(value, kPresentModes, sizeof(kPresentModes) / sizeof(kPresentModes[0]))) {
        result.error = "option '--present' expects one of " + joinList(kPresentModes, sizeof(kPresentModes) / sizeof(kPresentModes[0])) + " (or 'uncapped'), got '" + value + "'";
        return result;
      }
      options.present = value;
    } else if (argument == "--platform") {
      std::string value;
      if (!valueFor(index, value, result.error)) {
        return result;
      }
      if (!oneOf(value, kPlatforms, sizeof(kPlatforms) / sizeof(kPlatforms[0]))) {
        result.error = "option '--platform' expects one of " + joinList(kPlatforms, sizeof(kPlatforms) / sizeof(kPlatforms[0])) + ", got '" + value + "'";
        return result;
      }
      options.platform = value;
    } else if (argument == "--debug-hole") {
      std::string value;
      if (!valueFor(index, value, result.error)) {
        return result;
      }
      int x = 0;
      int z = 0;
      if (std::sscanf(value.c_str(), "%d,%d", &x, &z) != 2) {
        result.error = "option '--debug-hole' expects chunk coordinates as x,z, got '" + value + "'";
        return result;
      }
      options.debugHole = value;
    } else {
      result.error = "unknown option '" + argument + "'";
      return result;
    }
  }
  return result;
}

std::string commandLineUsage() {
  return
      "Vulkanic Voxels - ray-traced voxel terrain\n"
      "\n"
      "Usage: game [options]\n"
      "\n"
      "Options:\n"
      "  -h, --help                 print this and exit\n"
      "  --ray-traced-shadows       enable exact sun-shadow rays (off by default)\n"
      "  --far-lod                  enable the coarse far-terrain LOD field\n"
      "  --validation               enable the Khronos validation layer\n"
      "  --perf                     log slow frames\n"
      "  --present <mode>           immediate (uncapped, the default), mailbox or fifo\n"
      "  --platform <name>          auto (default), x11, wayland, null, cocoa or win32\n"
      "  --debug-term               color pixels by why the ray ended\n"
      "  --debug-hole <x,z>         far-LOD diagnostics over chunk (x,z)\n"
      "\n"
      "Every switch also has a VV_* environment-variable fallback. Run with\n"
      "--platform null for a headless smoke run.\n";
}

std::string describeOptions(const GameOptions& options) {
  std::string out;
  const auto add = [&out](const std::string& item) {
    if (!out.empty()) {
      out += ", ";
    }
    out += item;
  };
  if (options.rayTracedShadows) add("ray-traced-shadows");
  if (options.farLod) add("far-lod");
  if (options.validation) add("validation");
  if (options.perf) add("perf");
  if (!options.present.empty()) add("present " + options.present);
  if (!options.platform.empty()) add("platform " + options.platform);
  if (options.debugTerm) add("debug-term");
  if (!options.debugHole.empty()) add("debug-hole " + options.debugHole);
  return out;
}

namespace {
GameOptions& instance() {
  static GameOptions gameOptions;
  return gameOptions;
}
}

void setOptions(const GameOptions& options) {
  instance() = options;
}

const GameOptions& options() {
  return instance();
}

} // namespace vv::core
