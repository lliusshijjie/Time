# TimeLib 文档

欢迎查阅 TimeLib 的完整文档！

## 📚 文档索引

### 入门指南
- **[快速入门](QUICKSTART.md)** - 5分钟快速上手，适合初学者
- **[使用指南](USAGE.md)** - 详细的使用说明和最佳实践

### 参考文档
- **[API参考](API.md)** - 完整的API文档和函数签名
- **[设计文档](DESIGN.md)** - 架构设计、实现细节和设计决策

## 📖 文档结构

```
docs/
├── README.md           # 本文件 - 文档导航
├── QUICKSTART.md       # 快速入门教程
├── USAGE.md            # 详细使用指南
├── API.md              # API参考手册
└── DESIGN.md           # 设计和架构文档
```

## 🚀 推荐阅读路径

### 新手入门
1. 先阅读 [快速入门](QUICKSTART.md) 了解基本用法
2. 然后查看 [使用指南](USAGE.md) 学习更多功能
3. 遇到问题时参考 [API参考](API.md)

### 深入理解
1. 阅读 [设计文档](DESIGN.md) 了解架构和实现
2. 查看 `../examples/` 目录中的示例代码
3. 运行性能测试了解性能特性

### API 查询
直接查阅 [API参考](API.md)，所有类和函数都有详细说明。

## 💡 快速链接

### 常用功能
- [创建时间段](USAGE.md#duration时间段)
- [获取当前时间](USAGE.md#timepoint时间点)
- [格式化日期时间](USAGE.md#datetime日历时间)
- [性能测量](USAGE.md#timer计时器)
- [时区转换](USAGE.md#timezone时区)

### 进阶主题
- [性能优化](DESIGN.md#性能优化策略)
- [线程安全](API.md#线程安全)
- [与std::chrono互操作](USAGE.md#与stdchrono互操作)

## 🤝 贡献文档

欢迎改进文档！如果您发现：
- 文档中的错误或不清晰的地方
- 缺少的示例或用例
- 需要补充的内容

请提交 Issue 或 Pull Request。

## 📝 文档约定

### 代码示例
所有代码示例都可以直接编译运行（除非特别说明）。

### 命名约定
- **加粗** - 重要概念或类名
- `代码格式` - 代码、函数名、变量名
- *斜体* - 强调或术语

### 图标含义
- ✅ - 已支持的功能
- ⚠️ - 需要注意的事项
- 💡 - 提示和技巧
- 🔧 - 配置相关
- 📖 - 参考链接

## 🔍 搜索建议

使用浏览器的搜索功能（Ctrl+F / Cmd+F）可以快速定位内容：
- 搜索类名找到相关API
- 搜索函数名查看用法
- 搜索关键词找到相关章节

## 📞 获取帮助

- 查看 [README.md](../README.md) 了解项目概况
- 运行示例程序 `examples/main.cpp` 查看实际用法
- 查看 [Issues](https://github.com/yourusername/TimeLib/issues) 寻找解决方案
- 提出新的 Issue 寻求帮助

---

**Happy Coding! 🚀**

