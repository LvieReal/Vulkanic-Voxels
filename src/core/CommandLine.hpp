#pragma once

#include <string>
#include <vector>

namespace vv::core {

struct GameOptions final {
  bool help = false;
  bool rayTracedShadows = false;
  bool farLod = false;
  bool validation = false;
  bool perf = false;
  std::string present;
  std::string platform;
  bool debugTerm = false;
  std::string debugHole;
};

struct CommandLineResult final {
  GameOptions options;
  std::string error;

  bool ok() const { return error.empty(); }
};

GameOptions optionsFromEnvironment();
CommandLineResult parseCommandLine(const std::vector<std::string>& arguments);
std::string commandLineUsage();
std::string describeOptions(const GameOptions& options);
void setOptions(const GameOptions& options);
const GameOptions& options();

} // namespace vv::core
