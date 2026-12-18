
#include "Shell.h"

#include <iostream>
#include <sstream>
#include <string>

struct TestResult {
    std::string output;
    std::string error;
};

TestResult runShell(const std::string& commands) {
    std::istringstream input(commands);
    std::ostringstream output;
    std::ostringstream error;

    Shell shell(input, output, error);
    shell.run();

    return {output.str(), error.str()};
}

bool contains(
    const std::string& text,
    const std::string& expected
) {
    return text.find(expected) != std::string::npos;
}

void check(
    const std::string& name,
    bool condition,
    int& passed,
    int& failed
) {
    if (condition) {
        std::cout << "[PASS] " << name << '\n';
        ++passed;
    } else {
        std::cout << "[FAIL] " << name << '\n';
        ++failed;
    }
}

int main() {
    int passed = 0;
    int failed = 0;

    // Test 1: pwd
    {
        TestResult result = runShell("pwd\nexit\n");

        check(
            "pwd",
            contains(result.output, "/home/ali"),
            passed,
            failed
        );
    }

    // Test 2: cd
    {
        TestResult result =
            runShell("cd Documents\npwd\nexit\n");

        check(
            "cd",
            contains(result.output, "/home/ali/Documents"),
            passed,
            failed
        );
    }

    // Test 3: ls -a
    {
        TestResult result = runShell("ls -a\nexit\n");

        check(
            "ls -a",
            contains(result.output, ".bashrc"),
            passed,
            failed
        );
    }

    // Test 4: ls -l
    {
        TestResult result =
            runShell("ls -l Documents/main.cpp\nexit\n");

        check(
            "ls -l",
            contains(result.output, "29 Documents/main.cpp"),
            passed,
            failed
        );
    }

    // Test 5: file
    {
        TestResult result =
            runShell("file Documents/main.cpp\nexit\n");

        check(
            "file",
            contains(result.output, "C++ source, ASCII text"),
            passed,
            failed
        );
    }

    // Test 6: file with missing path
    {
        TestResult result =
            runShell("file missing.txt\nexit\n");

        check(
            "file error handling",
            contains(result.error, "No such file or directory"),
            passed,
            failed
        );
    }

    // Test 7: mv -v
    {
        TestResult result =
            runShell("mv -v Documents/main.cpp lab\nexit\n");

        check(
            "mv -v",
            contains(
                result.output,
                "renamed 'Documents/main.cpp' -> 'lab/main.cpp'"
            ),
            passed,
            failed
        );
    }

    // Test 8: mv -i
    {
        TestResult result = runShell(
            "mv -i lab/a.txt Documents/notes.txt\n"
            "n\n"
            "ls lab\n"
            "exit\n"
        );

        check(
            "mv -i",
            contains(result.output, "overwrite 'Documents/notes.txt'?") &&
            contains(result.output, "a.txt"),
            passed,
            failed
        );
    }

    // Test 9: mv -n
    {
        TestResult result = runShell(
            "mv -n lab/a.txt Documents/notes.txt\n"
            "ls lab\n"
            "exit\n"
        );

        check(
            "mv -n",
            contains(result.output, "a.txt"),
            passed,
            failed
        );
    }

    // Test 10: nano save
    {
        TestResult result = runShell(
            "nano lab/test.txt\n"
            "hello\n"
            ":wq\n"
            "file lab/test.txt\n"
            "exit\n"
        );

        check(
            "nano save",
            contains(result.output, "saved 'lab/test.txt'") &&
            contains(result.output, "ASCII text"),
            passed,
            failed
        );
    }

    // Test 11: nano quit without saving
    {
        TestResult result = runShell(
            "nano lab/unsaved.txt\n"
            "hello\n"
            ":q\n"
            "file lab/unsaved.txt\n"
            "exit\n"
        );

        check(
            "nano quit without saving",
            contains(
                result.error,
                "No such file or directory"
            ),
            passed,
            failed
        );
    }

    // Test 12: unknown command
    {
        TestResult result =
            runShell("unknowncommand\nexit\n");

        check(
            "unknown command",
            contains(result.error, "command not found"),
            passed,
            failed
        );
    }

    // Test 13: exit
    {
        TestResult result =
            runShell("exit\npwd\n");

        check(
            "exit",
            !contains(result.output, "/home/ali\n"),
            passed,
            failed
        );
    }

    // Test 14: tree Documents
    {
        TestResult result =
            runShell("tree Documents\nexit\n");

        check(
            "tree directory",
            contains(result.output, "Documents") &&
            contains(result.output, "main.cpp") &&
            contains(result.output, "notes.txt") &&
            contains(result.output, "students.csv") &&
            contains(result.output, "├──") &&
            contains(result.output, "└──"),
            passed,
            failed
        );
    }

    // Test 15: tree nested directory and hidden files
    {
        TestResult result =
            runShell("tree lab\nexit\n");

        check(
            "tree nested and hidden files",
            contains(result.output, ".hidden") &&
            contains(result.output, "src") &&
            contains(result.output, "x.py"),
            passed,
            failed
        );
    }

    // Test 16: tree error handling
    {
        TestResult result = runShell(
            "tree missing\n"
            "tree Documents/main.cpp\n"
            "tree Documents lab\n"
            "exit\n"
        );

        check(
            "tree error handling",
            contains(result.error, "No such file or directory") &&
            contains(result.error, "Not a directory") &&
            contains(result.error, "too many arguments"),
            passed,
            failed
        );
    }

    // Test 17: history display and numbering
    {
        TestResult result =
            runShell("pwd\nhistory\nexit\n");

        check(
            "history display and numbering",
            contains(result.output, "1  pwd") &&
            contains(result.output, "2  history"),
            passed,
            failed
        );
    }

    // Test 18: history records unknown commands
    {
        TestResult result = runShell(
            "unknowncommand\n"
            "history\n"
            "exit\n"
        );

        check(
            "history records unknown commands",
            contains(result.error, "command not found") &&
            contains(result.output, "1  unknowncommand") &&
            contains(result.output, "2  history"),
            passed,
            failed
        );
    }

    // Test 19: history error handling
    {
        TestResult result =
            runShell("history extra\nexit\n");

        check(
            "history error handling",
            contains(result.error, "too many arguments"),
            passed,
            failed
        );
    }

    std::cout << "\n-------------------------\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';
    std::cout << "-------------------------\n";

    return failed == 0 ? 0 : 1;
}
