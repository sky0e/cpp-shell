#include <iostream>   // For cout, cin, endl
#include <vector>     // For std::vector
#include <string>     // For std::string
#include <unistd.h>   // For fork, execvp, pipe, dup2, getcwd, chdir
#include <stdio.h>    // For perror
#include <stdlib.h>   // For getenv
#include <sys/wait.h> // For waitpid
#include <sys/types.h>// For pid_t
#include <pwd.h>      // For getpwuid

using namespace std;
using ll = long long;
string current_loc;

const string RESET = "\033[0m";
const string BOLD_RED = "\033[1;31m";
const string BOLD_GREEN = "\033[1;32m";
const string BOLD_YELLOW = "\033[1;33m";
const string BOLD_BLUE = "\033[1;34m";
const string BOLD_CYAN = "\033[1;36m";
const string BOLD_WHITE = "\033[1;37m";


string get_username()
{
    struct passwd *pw = getpwuid(getuid());
    if (pw)
    {
        return string(pw->pw_name);
    }
    return "user"; // Fallback
}

string get_host()
{
    char hostname[1024];
    if (gethostname(hostname, sizeof(hostname)) == 0)
    {
        return string(hostname);
    }
    return "linux"; // Fallback
}

void debug_print_vector(const std::vector<std::string> &args)
{
    std::cout << "\n--- DEBUG: Vector Contents ---" << std::endl;

    if (args.empty())
    {
        std::cout << "  [Empty Vector]" << std::endl;
    }
    else
    {
        for (size_t i = 0; i < args.size(); ++i)
        {
            // Using quoted strings helps find hidden spaces or tabs
            std::cout << "  args[" << i << "]: \"" << args[i] << "\"" << std::endl;
        }
    }

    // Remind yourself that for execvp, a NULL is required at the end
    std::cout << "  (Implicit end of vector)" << std::endl;
    std::cout << "------------------------------\n"
              << std::endl;
}
void cd(string s)
{
    if (s[0] == '~')
    {
        string b = getenv("HOME");
        for (int i = 1; i < s.length(); i++)
        {
            b += s[i];
        }
        s = b;
    }
    const char *a = s.c_str();
    if (chdir(a) != 0)
    {
        perror("shell\n");
    }
    return;
}
void pwd()
{
    char cwd[4000];

    if (getcwd(cwd, sizeof(cwd)) != nullptr)
    {
        std::cout << cwd << std::endl;
    }
    else
    {
        perror("pwd error");
    }
}

void logic(vector<vector<string>> ara)
{
    if (ara.empty() || ara[0].empty())
    {
        return;
    }
    if (ara.size() == 1)
    {
        vector<string> ar = ara[0];
        if (ar[0] == "cd")
        {
            if (ar.size() < 2)
            {
                cout << "Error: No argument provided" << endl;
                return;
            }
            cd(ar[1]);
            return;
        }
        if (ar[0] == "pwd")
        {
            pwd();
            return;
        }
        pid_t pid = fork();
        if (pid == 0)
        {
            int n = ar.size();
            char *a[n + 1];
            for (int i = 0; i < n; i++)
            {
                a[i] = &(ar[i][0]);
            }
            a[n] = NULL;
            if (execvp(a[0], (char *const *)a) == -1)
            {
                perror("error while doing execvp\n");
            }
            _exit(1);
        }
        else
        {
            int status;
            waitpid(pid, &status, 0);
            return;
        }
    }
    else
    {
        int num_cmds = ara.size();
        int prev_pipe_read = -1;

        for (int i = 0; i < num_cmds; i++)
        {
            int fd[2];
            if (i < num_cmds - 1)
            {
                if (pipe(fd) == -1)
                {
                    perror("pipe");
                    return;
                }
            }

            pid_t pid = fork();

            if (pid == 0)
            {
                if (prev_pipe_read != -1)
                {
                    dup2(prev_pipe_read, STDIN_FILENO);
                    close(prev_pipe_read);
                }
                if (i < num_cmds - 1)
                {
                    dup2(fd[1], STDOUT_FILENO);
                    close(fd[1]);
                    close(fd[0]);
                }

                int n = ara[i].size();
                char *a[n + 1];
                for (int j = 0; j < n; j++)
                {
                    a[j] = &(ara[i][j][0]);
                }
                a[n] = NULL;

                if (execvp(a[0], (char *const *)a) == -1)
                {
                    perror("execvp");
                }
                _exit(1);
            }
            else
            {
                if (prev_pipe_read != -1)
                {
                    close(prev_pipe_read);
                }
                if (i < num_cmds - 1)
                {
                    close(fd[1]);
                    prev_pipe_read = fd[0];
                }
            }
        }

        for (int i = 0; i < num_cmds; i++)
        {
            wait(NULL);
        }
    }
}

int main()
{
    const char *home = getenv("HOME");
    if (home != nullptr)
    {
        chdir(home);
    }
    vector<string> History;
    string username = get_username();
    string host = get_host();
    current_loc = home;

    while (1)
    {
        char cwd[4000];

        if (getcwd(cwd, sizeof(cwd)) != nullptr)
        {
            current_loc = cwd;
        }
        vector<vector<string>> pipe_stor;

        vector<string> arg;
        cout << BOLD_WHITE << "┌──("
             << BOLD_GREEN << username << "@" << host
             << BOLD_WHITE << ") - ["
             << BOLD_BLUE << current_loc
             << BOLD_WHITE << "]\n└─$ "
             << RESET << std::flush;
        string input;
        std::getline(std::cin, input);
        History.push_back(input);
        if (input == "exit")
        {
            return 0;
        }
        string a = "";
        for (int i = 0; i < input.length(); i++)
        {
            if (input[i] == '"' || input[i] == '\'')
            {
                continue;
            }
            if (input[i] == '|')
            {
                if (a != "")
                {
                    arg.push_back(a);
                    a = "";
                }
                pipe_stor.push_back(arg);
                arg.clear();
                continue;
            }

            if (input[i] == ' ')
            {
                if (a != "")
                {
                    arg.push_back(a);
                }
                a = "";
                continue;
            }
            a += input[i];
        }
        if (a != "")
        {
            arg.push_back(a);
        }
        pipe_stor.push_back(arg);
        arg.clear();
        // debug_print_vector(arg);
        logic(pipe_stor);
        cout << endl;
    }
    return 0;
}