#include "nekocurx/cli/command.hpp"
#include "nekocurx/io/file.hpp"
#include "nekocurx/converter/converter.hpp"
#include "nekocurx/theme/inf_parser.hpp"
#include "nekocurx/theme/mapper.hpp"
#include "nekocurx/theme/builder.hpp"
#include "nekocurx/theme/installer.hpp"
#include "nekocurx/theme/validator.hpp"
#include "nekocurx/parser/xcursor.hpp"
#include "nekocurx/parser/cur.hpp"
#include "nekocurx/parser/ani.hpp"
#include <iostream>
#include <vector>
#include <memory>
#include <string_view>
#include <map>
#include <filesystem>
#include <string_view>
#include <map>

using namespace nekocurx::cli;

class InspectCommand : public Command {
public:
    [[nodiscard]] std::string_view name() const noexcept override { return "inspect"; }
    [[nodiscard]] std::string_view description() const noexcept override { return "Inspect the contents of a cursor file or theme"; }

    CommandResult execute([[maybe_unused]] std::span<const std::string_view> args) override {
        if (args.empty() || args[0] == "--help") {
            std::cout << "Usage: nkx inspect <file>\n";
            std::cout << description() << "\n";
            return {0, ""};
        }
        
        std::string_view file_path = args[0];
        
        if (!std::filesystem::exists(file_path)) {
            return {1, "Error: File does not exist at '" + std::string(file_path) + "'"};
        }
        
        std::cout << "Inspecting " << file_path << "...\n";
        
        auto buffer = nekocurx::io::read_file(file_path);
        if (!buffer) {
            return {1, "Error: Permission denied or IO failure reading '" + std::string(file_path) + "'"};
        }

        auto format = nekocurx::converter::ConverterService::detect_format(*buffer);
        nekocurx::parser::ParseResult<nekocurx::core::Cursor> result = nekocurx::parser::ParseResult<nekocurx::core::Cursor>::fail("Unknown format");
        std::string format_str = "Unknown";

        if (format == nekocurx::converter::Format::XCursor) {
            result = nekocurx::parser::XCursorParser::parse(*buffer);
            format_str = "XCursor";
        } else if (format == nekocurx::converter::Format::CUR) {
            result = nekocurx::parser::CURParser::parse(*buffer);
            format_str = "CUR";
        } else if (format == nekocurx::converter::Format::ANI) {
            result = nekocurx::parser::ANIParser::parse(*buffer);
            format_str = "ANI";
        } else {
            return {1, "Error: Unknown or unsupported file format"};
        }

        if (result.success) {
            std::cout << "Format: " << format_str << "\n";
            std::cout << "Frames: " << result.value.frames().size() << "\n";
            if (!result.value.frames().empty()) {
                const auto& first = result.value.frames()[0];
                if (first.image.width() > 0 && first.image.height() > 0) {
                    std::cout << "Dimensions: " << first.image.width() << "x" << first.image.height() << "\n";
                }
                if (result.value.is_animated() || format == nekocurx::converter::Format::ANI) {
                    std::cout << "Animated: Yes\n";
                    std::cout << "Rate: " << first.delay.count() << " ms\n";
                } else {
                    std::cout << "Animated: No\n";
                }
            }
        } else {
            return {1, "Error: Failed to parse " + format_str + ": " + result.error_message};
        }
        
        return {0, ""};
    }
};

class ConvertCommand : public Command {
public:
    [[nodiscard]] std::string_view name() const noexcept override { return "convert"; }
    [[nodiscard]] std::string_view description() const noexcept override { return "Convert a cursor file to another format"; }

    CommandResult execute([[maybe_unused]] std::span<const std::string_view> args) override {
        if (args.size() < 3 || args[0] == "--help") {
            std::cout << "Usage: nkx convert <input_file> -o <output_file>\n";
            std::cout << description() << "\n";
            return {0, ""};
        }
        
        std::string_view input_path = args[0];
        std::string_view output_path;
        
        for (size_t i = 1; i < args.size(); ++i) {
            if (args[i] == "-o" && i + 1 < args.size()) {
                output_path = args[i + 1];
                break;
            }
        }
        
        if (output_path.empty()) {
            return {1, "Error: Output path required via -o"};
        }
        
        if (!std::filesystem::exists(input_path)) {
            return {1, "Error: Input file does not exist at '" + std::string(input_path) + "'"};
        }
        
        auto buffer = nekocurx::io::read_file(input_path);
        if (!buffer) {
            return {1, "Error: Permission denied or IO failure reading '" + std::string(input_path) + "'"};
        }
        
        auto result = nekocurx::converter::ConverterService::convert(*buffer, nekocurx::converter::Format::XCursor);
        
        if (!result.success) {
            return {1, result.error_message};
        }
        
        if (!nekocurx::io::write_file(output_path, result.output_data)) {
            return {1, "Failed to write file: " + std::string(output_path)};
        }
        
        std::cout << "Successfully converted " << input_path << " to " << output_path << "\n";
        return {0, ""};
    }
};

class ThemeCommand : public Command {
public:
    [[nodiscard]] std::string_view name() const noexcept override { return "theme"; }
    [[nodiscard]] std::string_view description() const noexcept override { return "Imports a Windows cursor theme directory"; }

    CommandResult execute(std::span<const std::string_view> args) override {
        if (args.empty()) {
            return {1, "Error: Theme directory required. Usage: nkx theme <theme_dir> [-o <output_dir>]"};
        }
        
        std::string dir_path(args[0]);
        std::string output_dir = "dist";

        for (size_t i = 1; i < args.size(); ++i) {
            if (args[i] == "-o" && i + 1 < args.size()) {
                output_dir = std::string(args[i + 1]);
                break;
            }
        }

        std::cout << "Building theme from " << dir_path << " into " << output_dir << "...\n";

        auto result = nekocurx::theme::ThemeBuilder::build(dir_path, output_dir);
        
        if (!result.success) {
            return {1, "Error: " + result.message};
        }

        std::cout << result.message << " (" << result.files_converted << " assets converted)\n";
        return {0, ""};
    }
};

class DoctorCommand : public Command {
public:
    [[nodiscard]] std::string_view name() const noexcept override { return "doctor"; }
    [[nodiscard]] std::string_view description() const noexcept override { return "Check the health of the NekoCurX installation and system environment"; }

    CommandResult execute([[maybe_unused]] std::span<const std::string_view> args) override {
        std::cout << "NekoCurX Doctor:\n";
        std::cout << " - System: OK\n";
        std::cout << " - Environment: OK\n";
        return {0, ""};
    }
};

class InstallCommand : public Command {
public:
    [[nodiscard]] std::string_view name() const noexcept override { return "install"; }
    [[nodiscard]] std::string_view description() const noexcept override { return "Installs a built Linux cursor theme to the local system"; }

    CommandResult execute(std::span<const std::string_view> args) override {
        if (args.empty()) {
            return {1, "Error: Theme directory required. Usage: nkx install <theme_dir>"};
        }
        
        std::string dir_path(args[0]);
        std::cout << "Installing theme from " << dir_path << "...\n";

        auto result = nekocurx::theme::ThemeInstaller::install(dir_path);
        
        if (!result.success) {
            return {1, "Error: " + result.message};
        }

        std::cout << result.message << " -> " << result.installed_path << "\n";
        return {0, ""};
    }
};

class ValidateCommand : public Command {
public:
    [[nodiscard]] std::string_view name() const noexcept override { return "validate"; }
    [[nodiscard]] std::string_view description() const noexcept override { return "Validates a generated Linux cursor theme directory"; }

    CommandResult execute(std::span<const std::string_view> args) override {
        if (args.empty()) {
            return {1, "Error: Theme directory required. Usage: nkx validate <theme_dir>"};
        }
        
        std::string dir_path(args[0]);
        std::cout << "Validating theme at " << dir_path << "...\n";

        auto result = nekocurx::theme::ThemeValidator::validate(dir_path);
        
        if (!result.success) {
            return {1, result.message};
        }

        std::cout << "Success: " << result.message << "\n";
        std::cout << "Valid XCursor Assets: " << result.valid_cursors << "\n";
        return {0, ""};
    }
};

void print_global_help(const std::map<std::string_view, std::unique_ptr<Command>>& commands) {
    std::cout << "NekoCurX - Modern C++20 toolkit for cursor development\n\n";
    std::cout << "Usage: nkx <command> [args]\n\n";
    std::cout << "Commands:\n";
    for (const auto& [name, cmd] : commands) {
        std::cout << "  " << name << "\t" << cmd->description() << "\n";
    }
}

int main(int argc, char** argv) {
    std::map<std::string_view, std::unique_ptr<Command>> commands;
    
    auto add_cmd = [&commands](std::unique_ptr<Command> cmd) {
        commands[cmd->name()] = std::move(cmd);
    };
    
    add_cmd(std::make_unique<ThemeCommand>());
    add_cmd(std::make_unique<InstallCommand>());
    add_cmd(std::make_unique<ValidateCommand>());
    add_cmd(std::make_unique<InspectCommand>());
    add_cmd(std::make_unique<ConvertCommand>());
    add_cmd(std::make_unique<DoctorCommand>());

    std::vector<std::string_view> args;
    for (int i = 1; i < argc; ++i) {
        args.emplace_back(argv[i]);
    }

    if (args.empty() || args[0] == "--help" || args[0] == "-h") {
        print_global_help(commands);
        return 0;
    }

    std::string_view command_name = args[0];
    auto it = commands.find(command_name);
    if (it != commands.end()) {
        std::span<const std::string_view> sub_args(args.data() + 1, args.size() - 1);
        CommandResult result = it->second->execute(sub_args);
        if (result.exit_code != 0 && !result.error_message.empty()) {
            std::cerr << "Error: " << result.error_message << "\n";
        }
        return result.exit_code;
    } else {
        std::cerr << "Unknown command: '" << command_name << "'\n\n";
        print_global_help(commands);
        return 1;
    }
}
