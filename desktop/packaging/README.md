# Windows 发布流水线

正式版发布必须按以下顺序执行：

1. 使用 Visual Studio 2022 的 Release 配置构建；
2. 运行 CTest 与 127 项功能验收；
3. 使用 `cpack -C Release` 生成 ZIP/MSIX/WiX 等发行物；
4. 用企业代码签名证书签名 EXE、DLL 和安装包；
5. 在干净 Windows 10/11 虚拟机安装、升级、卸载并验证数据迁移；
6. 发布校验和、SBOM、许可证清单和回滚版本。

当前仓库只提供 CPack 配置和 CI 构建入口，未生成签名安装包。
