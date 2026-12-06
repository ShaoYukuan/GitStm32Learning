# VS Code 使用说明

本目录的 VS Code 只用来**写代码**：自动补全、跳转定义、语法报错。
编译、调试、烧录全部在 Keil 里完成。

## 怎么用

1. VS Code 打开本目录（`D:\F407ZGT6复刻学习OTA\Project\00_Template_F407ZGT6`）。
2. 改 `User/Src`、`Hardware/Src`、`Hardware/Inc` 里的代码。
3. 回 Keil 打开 `F407_Template.uvprojx`，正常编译、下载、调试。

两边操作的是同一份文件，不需要同步。

## 配置说明

- `.vscode/c_cpp_properties.json`：头文件路径和宏（`STM32F40_41xxx`、`USE_STDPERIPH_DRIVER`），决定了补全能否工作。
- `.vscode/settings.json`：编辑器设置和搜索排除规则。
- `.vscode/extensions.json`：推荐 C/C++ 扩展。

## 补全不工作时的排查

补全依赖两层设置，缺一层都不行：

1. **全局**（用户级 `settings.json`）：`C_Cpp.autocomplete` 必须是 `Default`（不能是 `Disabled`），`editor.suggestOnTriggerCharacters` 必须是 `true`（否则输入 `.` 或 `->` 不弹成员列表）。
2. **本工程**（`.vscode/c_cpp_properties.json`）：头文件路径和宏要正确。

改完任何设置后，按 `Ctrl+Shift+P` → 输入 `Reload Window` 回车，让 VS Code 重新加载。

验证方法：在 `main.c` 里输入 `GPIO_` 应弹出库函数列表；输入一个结构体变量后跟 `.`，应弹出它的成员。

## 注意

- 代码写在 `User/Src` 或 `Hardware/Src`，别直接改 `Libraries` 里的库文件。
- 新增 `.c` 文件后，记得在 Keil 工程里也添加一次，否则 Keil 不会编译它。
- 不要在 VS Code 里按 F5 期待调试——调试配置已移除，请用 Keil。
- `main.c` 里用了 `printf` 却没 `#include <stdio.h>`，这是原工程自带的小毛病，Keil 下同样会警告，不影响补全。
