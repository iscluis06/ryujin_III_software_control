
#include "utils/safe_execute.h"

#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

bool SafeExecute(const std::string &binary, const std::vector<std::string> &args, bool suppress_output) {
    pid_t pid = fork();
    if (pid < 0) {
        std::cerr << "fork() failed: " << strerror(errno) << std::endl;
        return false;
    }
    if (pid == 0) {
        if (suppress_output) {
            int dev_null = open("/dev/null", O_WRONLY);
            if (dev_null != -1) {
                dup2(dev_null, STDOUT_FILENO);
                dup2(dev_null, STDERR_FILENO);
                close(dev_null);
            }
        }
        std::vector<char *> argv;
        argv.push_back(const_cast<char *>(binary.c_str()));
        for (const auto &arg: args) {
            argv.push_back(const_cast<char *>(arg.c_str()));
        }
        argv.push_back(nullptr);

        gid_t real_gid = getgid();
        if (setresgid(real_gid, real_gid, real_gid) != 0) {
            _exit(127);
        }

        execvp(binary.c_str(), argv.data());
        _exit(127);
    }
    int status = 0;
    if (waitpid(pid, &status, 0) == -1) {
        std::cerr << "waitpid() failed: " << strerror(errno) << std::endl;
        return false;
    }
    return WIFEXITED(status) && (WEXITSTATUS(status) == 0);
}
