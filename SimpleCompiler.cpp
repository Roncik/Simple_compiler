#include <iostream>
#include <optional>
#include <fstream>
#include <vector>
#include <sstream>

#define SYSCALL_EXIT 60

enum class TokenType
{
    tok_semicolon,
    tok_return,
    tok_intlit,
    tok_name
};

struct Token
{
    TokenType type;
    std::optional<std::string> value;
};

std::vector<Token> tokenize(std::string file)
{
    std::vector<Token> tokens;

    for (size_t i = 0; i < file.length(); ++i)
    {
        char& c = file.at(i);
        std::string buffer;

        if (std::isalpha(c))
        {
            buffer.push_back(c);
            ++i;
            while (std::isalnum(file.at(i)))
            {
                buffer.push_back(file.at(i));
                ++i;
            }
            --i;

            if (buffer == "return")
                tokens.push_back({ .type = TokenType::tok_return });
            else
                tokens.push_back({ .type = TokenType::tok_name, .value = buffer });
        }
        else if (std::isdigit(c))
        {
            buffer.push_back(c);
            ++i;
            while (std::isdigit(file.at(i)))
            {
                buffer.push_back(file.at(i));
                ++i;
            }
            --i;

            tokens.push_back({ .type = TokenType::tok_intlit, .value = buffer });
        }
        else if (c == ';')
        {
            tokens.push_back({ .type = TokenType::tok_semicolon });
        }
        else
            continue;
    }

    return tokens;
}

std::string assembler_tokens(const std::vector<Token>& tokens)
{
    if (tokens.empty())
        return "";

    std::stringstream output;
    output << "global _start\n_start:\n";

    for (size_t i = 0; i < tokens.size(); ++i)
    {
        const Token& token = tokens.at(i);
        
        if (token.type == TokenType::tok_return)
        {
            if (!((i + 2) < tokens.size() && tokens.at(i + 1).type == TokenType::tok_intlit && tokens.at(i + 2).type == TokenType::tok_semicolon))
            {
                std::cerr << "Bad syntax for \"return\" detected.\n";
                exit(1);
            }

            output << "    mov rax, " << SYSCALL_EXIT << std::endl;
            output << "    mov rdi, " << *tokens.at(i + 1).value << std::endl;
            output << "    syscall" << std::endl;
        }

    }

    return output.str();
}


int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        std::cerr << "Bad usage! Usage:\nSimpleCompiler.exe <inputFilePath> <outputFilePath>\n";
        exit(1);
    }

    std::ifstream file(argv[1]);
    if (!file)
    {
        std::cerr << "Couldn't open input file\n";
        exit(1);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    std::vector<Token> tokens = tokenize(buffer.str());

    std::string assembly = assembler_tokens(tokens);

    std::ofstream outputfile(argv[2]);
    if (!outputfile)
    {
        std::cerr << "Couldn't create output file\n";
        exit(1);
    }
    outputfile << assembly;
    outputfile.close();

    //

    return 0;
}
