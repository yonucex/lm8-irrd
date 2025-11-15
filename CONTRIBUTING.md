# Contributing to LM8-IRRD Modbus Library

First off, thank you for considering contributing to LM8-IRRD Modbus Library! 🎉

## Table of Contents

- [Code of Conduct](#code-of-conduct)
- [How Can I Contribute?](#how-can-i-contribute)
- [Development Setup](#development-setup)
- [Coding Standards](#coding-standards)
- [Commit Messages](#commit-messages)
- [Pull Request Process](#pull-request-process)

## Code of Conduct

This project and everyone participating in it is governed by our commitment to provide a welcoming and harassment-free environment for everyone.

## How Can I Contribute?

### Reporting Bugs

Before creating bug reports, please check the existing issues to avoid duplicates. When you create a bug report, include as many details as possible:

- **Use a clear and descriptive title**
- **Describe the exact steps to reproduce the problem**
- **Provide specific examples**
- **Describe the behavior you observed and what you expected**
- **Include your environment details** (OS, compiler version, etc.)

### Suggesting Enhancements

Enhancement suggestions are tracked as GitHub issues. When creating an enhancement suggestion:

- **Use a clear and descriptive title**
- **Provide a detailed description of the suggested enhancement**
- **Explain why this enhancement would be useful**
- **List any alternatives you've considered**

### Pull Requests

1. Fork the repository
2. Create a new branch from `main`
3. Make your changes
4. Test your changes thoroughly
5. Update documentation if needed
6. Submit a pull request

## Development Setup

### Prerequisites

```bash
# Ubuntu/Debian
sudo apt install build-essential git

# Fedora/RHEL
sudo dnf install gcc make git

# macOS
xcode-select --install
brew install git
```

### Building the Project

```bash
# Clone your fork
git clone https://github.com/yourusername/lm8-modbus.git
cd lm8-modbus

# Build
make

# Run tests
make test  # (when available)

# Clean
make clean
```

## Coding Standards

### C Code Style

- Use C99 standard
- Follow existing code style
- Use 4 spaces for indentation (no tabs)
- Maximum line length: 100 characters
- Use descriptive variable names

#### Example:

```c
// Good
uint16_t lm8_read_weight(uint8_t device_addr, uint8_t *buffer)
{
    // Implementation
}

// Bad
uint16_t rdwt(uint8_t da, uint8_t *b)
{
    // Implementation
}
```

### Naming Conventions

- **Functions**: `lm8_action_description()` (lowercase with underscores)
- **Macros/Constants**: `LM8_CONSTANT_NAME` (uppercase with underscores)
- **Types**: `lm8_type_name_t` (lowercase with `_t` suffix)
- **Variables**: `descriptive_name` (lowercase with underscores)

### Comments

```c
/**
 * Brief description of function
 * 
 * Detailed description if needed
 * 
 * @param param1 Description of param1
 * @param param2 Description of param2
 * @return Description of return value
 */
uint16_t lm8_function_name(uint8_t param1, uint8_t *param2);
```

### Error Handling

Always check return values and handle errors appropriately:

```c
// Good
if (lm8_serial_send(fd, buffer, len) < 0) {
    fprintf(stderr, "Failed to send data\n");
    return -1;
}

// Bad
lm8_serial_send(fd, buffer, len);  // Ignoring return value
```

## Commit Messages

### Format

```
<type>: <subject>

<body>

<footer>
```

### Types

- `feat`: New feature
- `fix`: Bug fix
- `docs`: Documentation changes
- `style`: Code style changes (formatting, etc.)
- `refactor`: Code refactoring
- `test`: Adding or updating tests
- `chore`: Maintenance tasks

### Examples

```
feat: Add support for Modbus TCP

Implement TCP/IP communication alongside RTU protocol.
Maintains backward compatibility with existing RS232/RS485 code.

Closes #123
```

```
fix: Correct CRC calculation for negative values

The CRC16 calculation was incorrect when handling negative
weight values in two's complement format.

Fixes #456
```

## Pull Request Process

### Before Submitting

- [ ] Code compiles without warnings
- [ ] Code follows the style guidelines
- [ ] Comments are added for complex logic
- [ ] Documentation is updated if needed
- [ ] Commit messages follow the format
- [ ] Branch is up to date with main

### Submitting

1. Push your changes to your fork
2. Go to the original repository
3. Click "New Pull Request"
4. Select your fork and branch
5. Fill in the PR template:
   - Title: Brief description
   - Description: Detailed explanation
   - Related issues: Reference any issues
   - Testing: How you tested the changes

### PR Template

```markdown
## Description
Brief description of changes

## Motivation and Context
Why is this change needed?

## How Has This Been Tested?
Describe testing performed

## Types of Changes
- [ ] Bug fix (non-breaking change)
- [ ] New feature (non-breaking change)
- [ ] Breaking change
- [ ] Documentation update

## Checklist
- [ ] Code follows style guidelines
- [ ] Self-review completed
- [ ] Comments added
- [ ] Documentation updated
- [ ] No new warnings
- [ ] Tests added/updated
```

### Review Process

1. Maintainers will review your PR
2. Address any feedback
3. Once approved, your PR will be merged
4. Your contribution will be acknowledged

## Testing

### Manual Testing

```bash
# Build and run example
make
./example_usage

# Test with real hardware (if available)
sudo ./lm8_controller
```

### Future: Automated Testing

We plan to add automated tests. Contributions welcome!

## Documentation

### Code Documentation

- Add function comments using Doxygen-style
- Update README.md for new features
- Add examples for new functionality

### Examples

When adding new features, provide usage examples:

```c
// In example_usage.c or new example file
void example_new_feature(void) {
    // Demonstrate the new feature
}
```

## Additional Resources

### Useful Links

- [Modbus Protocol Specification](https://modbus.org/docs/Modbus_Application_Protocol_V1_1b3.pdf)
- [LM8-IRRD Manual](docs/LM8-IRRD.pdf)
- [C99 Standard](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1256.pdf)

### Communication

- GitHub Issues: Bug reports and feature requests
- GitHub Discussions: General questions and ideas
- Email: For security issues only

## Recognition

Contributors will be acknowledged in:
- README.md (Contributors section)
- CHANGELOG.md
- GitHub contributors page

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

---

Thank you for contributing to LM8-IRRD Modbus Library! 🚀
