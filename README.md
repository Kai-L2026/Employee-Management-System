# Employee-Management-System

基于 C++ 多态的职工管理系统，使用 Visual Studio 开发，用于练习面向对象三大特性、动态内存管理与文件持久化。

## 功能
- 职工信息管理：添加、显示、删除、修改、查找职工
- 多态设计：普通员工（Employee）、经理（Manager）、老板（Boss）继承基类 Worker，通过虚函数/纯虚函数实现不同岗位职责与薪资信息
- 排序功能：按职工编号进行排序
- 清空数据：支持清空文件中的职工记录
- 文件持久化：使用 `ifstream` / `ofstream` 读写文件，程序重启后可恢复数据
- 控制台菜单交互：循环菜单选择，支持安全退出确认

## 技术栈
- C++ 面向对象：封装、继承、多态、纯虚函数
- 动态内存管理：`new` / `delete`
- 文件流操作：`ifstream` / `ofstream`
- Visual Studio 多文件工程

## 运行方式
1. 使用 Visual Studio 打开文件夹中的项目工程文件（`.vcxproj` / `.sln`）
2. 重新生成解决方案后运行

## 作者
Kai-L2026
