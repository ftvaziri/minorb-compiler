#include <fstream>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "src/lexer/Lexer.h"
#include "src/lexer/Diagnostic.h"
#include "src/parser/Ast.h"
#include "src/parser/AstPrinter.h"
#include "src/parser/Parser.h"
#include "src/highlighter/Highlighter.h"
#include "src/highlighter/AnsiRenderer.h"
#include "src/highlighter/HtmlRenderer.h"

namespace {

// Built-in example, used when no input file is given.
const char* const kDemoSource = R"(
main: function integer () = {
    x: integer = 10;
    y: integer = f(g(x));
    return y;
}
)";

struct Options {
    std::string inputPath;                 // empty -> built-in demo
    std::string htmlPath = "output.html";
    bool noAnsi = false;
    bool showTokens = false;
    bool showAst = false;
    bool help = false;
};

void printUsage(std::ostream& out) {
    out << "Usage: minorb [options] [source-file]\n"
           "\n"
           "With no source file, a built-in example is highlighted.\n"
           "\n"
           "Options:\n"
           "  --html <path>   Write HTML output to <path> (default: output.html)\n"
           "  --no-ansi       Do not print the ANSI-colored source to stdout\n"
           "  --tokens        Print every token with its highlight category\n"
           "  --ast           Print the AST\n"
           "  -h, --help      Show this help\n"
           "\n"
           "Exit codes: 0 ok, 1 lexical/syntax errors found, 2 cannot read input,\n"
           "            3 cannot write HTML output, 4 bad command line.\n";
}

bool parseArgs(int argc, char* argv[], Options& opts) {
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            opts.help = true;
        } else if (arg == "--no-ansi") {
            opts.noAnsi = true;
        } else if (arg == "--tokens") {
            opts.showTokens = true;
        } else if (arg == "--ast") {
            opts.showAst = true;
        } else if (arg == "--html") {
            if (i + 1 >= argc) {
                std::cerr << "error: --html requires a path\n";
                return false;
            }
            opts.htmlPath = argv[++i];
        } else if (!arg.empty() && arg[0] == '-') {
            std::cerr << "error: unknown option '" << arg << "'\n";
            return false;
        } else if (opts.inputPath.empty()) {
            opts.inputPath = arg;
        } else {
            std::cerr << "error: more than one input file given\n";
            return false;
        }
    }
    return true;
}

bool readFile(const std::string& path, std::string& contents) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }
    contents.assign(std::istreambuf_iterator<char>(in),
                    std::istreambuf_iterator<char>());
    return true;
}

const char* categoryName(HighlightClass category) {
    switch (category) {
        case HighlightClass::Keyword:   return "Keyword";
        case HighlightClass::Type:      return "Type";
        case HighlightClass::Function:  return "Function";
        case HighlightClass::Variable:  return "Variable";
        case HighlightClass::Literal:   return "Literal";
        case HighlightClass::Operator:  return "Operator";
        case HighlightClass::Delimiter: return "Delimiter";
        case HighlightClass::Comment:   return "Comment";
        case HighlightClass::Error:     return "Error";
        case HighlightClass::Plain:     return "Plain";
    }
    return "Plain";
}

void printDiagnostics(const std::vector<Diagnostic>& diagnostics,
                      const std::string& kind,
                      const std::string& fallbackFile) {
    for (const auto& d : diagnostics) {
        const std::string& file =
            d.location.filename.empty() ? fallbackFile : d.location.filename;
        std::cerr << file << ":" << d.location.line << ":" << d.location.col
                  << ": " << kind << " error: " << d.message << "\n";
    }
}

void printTokens(const std::vector<HighlightedToken>& highlighted) {
    for (const auto& item : highlighted) {
        if (item.category == HighlightClass::Plain) {
            continue;   // skip whitespace
        }
        std::cout << item.token.location.line << ":" << item.token.location.col
                  << "  " << item.token.lexeme << " -> "
                  << categoryName(item.category) << "\n";
    }
}

} // namespace

int main(int argc, char* argv[]) {
    Options opts;
    if (!parseArgs(argc, argv, opts)) {
        printUsage(std::cerr);
        return 4;
    }
    if (opts.help) {
        printUsage(std::cout);
        return 0;
    }

    // Input
    std::string source;
    std::string filename;

    if (opts.inputPath.empty()) {
        source = kDemoSource;
        filename = "demo.minorb";
    } else {
        filename = opts.inputPath;
        if (!readFile(filename, source)) {
            std::cerr << "error: cannot read '" << filename << "'\n";
            return 2;
        }
    }

    // 1. Lexical analysis
    Lexer lexer(source, filename);
    std::vector<Token> tokens = lexer.tokenize();

    // 2. Parsing (the parser gets a copy; the highlighter needs the full stream)
    Parser parser(tokens);
    std::unique_ptr<Node> ast = parser.parse();

    // 3. Highlighting
    Highlighter highlighter;
    std::vector<HighlightedToken> highlighted =
        highlighter.highlight(tokens, ast.get());

    // 4. Diagnostics
    printDiagnostics(lexer.diagnostics(), "lexical", filename);
    printDiagnostics(parser.diagnostics(), "syntax", filename);
    const bool hasErrors =
        !lexer.diagnostics().empty() || !parser.diagnostics().empty();

    // 5. Optional dumps
    if (opts.showAst && ast) {
        std::cout << "--- AST ---\n";
        dumpAst(*ast, std::cout);
    }
    if (opts.showTokens) {
        std::cout << "--- Tokens ---\n";
        printTokens(highlighted);
    }

    // 6. ANSI output
    if (!opts.noAnsi) {
        AnsiRenderer ansi;
        std::cout << ansi.render(highlighted) << '\n';
    }

    // 7. HTML output
    HtmlRenderer html;
    std::ofstream htmlFile(opts.htmlPath, std::ios::binary);
    if (!htmlFile.is_open()) {
        std::cerr << "error: cannot write '" << opts.htmlPath << "'\n";
        return 3;
    }
    htmlFile << html.render(highlighted);
    htmlFile.close();
    std::cout << "HTML output saved to " << opts.htmlPath << "\n";

    return hasErrors ? 1 : 0;
}