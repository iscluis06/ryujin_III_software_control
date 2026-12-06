#ifndef RYUJINIII_SAFE_EXECUTE_H
#define RYUJINIII_SAFE_EXECUTE_H

#include <fcntl.h>
#include <iostream>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>
/**
 * Executes a binary directly without a shell.
 * @param binary The name or path of the binary (e.g., "magick", "/usr/bin/git").
 * @param args Vector of argument strings (do NOT include the binary name here).
 * @param suppress_output If true, redirects stdout and stderr to /dev/null.
 * @return true if the command exited with status code 0, false otherwise.
 */
bool SafeExecute(const std::string &binary, const std::vector<std::string> &args, bool suppress_output = false);

#endif // RYUJINIII_SAFE_EXECUTE_H
