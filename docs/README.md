# QxOrm 数据库查询项目

基于 QxOrm 1.4.8 的 Qt 数据库查询演示项目，展示了 ORM 的各种使用方法。

## 项目结构

```
QxOrmQuery/
├── src/                    # 源代码目录
│   ├── main.cpp           # 主程序入口
│   ├── database/          # 数据库管理
│   │   ├── DatabaseManager.h
│   │   └── DatabaseManager.cpp
│   ├── models/            # 数据模型(ORM映射)
│   │   ├── User.h/cpp     # 用户模型
│   │   ├── Product.h/cpp  # 产品模型
│   │   └── Order.h/cpp    # 订单模型
│   └── dao/               # 数据访问对象
│       ├── UserDao.h/cpp
│       ├── ProductDao.h/cpp
│       └── OrderDao.h/cpp
├── tests/                 # 测试目录
├── docs/                  # 文档目录
├── output/                # 输出目录(可执行文件)
└── QxOrmQuery.pro        # Qt项目配置文件
```

## 功能特性

### 1. 数据模型 (ORM映射)
- **User**: 用户表，包含ID、姓名、邮箱、年龄、活跃状态等字段
- **Product**: 产品表，包含ID、名称、描述、价格、库存、分类ID等字段
- **Order**: 订单表，包含ID、用户ID、产品ID、数量、总价、状态等字段

### 2. 数据访问对象 (DAO)
每个模型都有对应的DAO类，提供以下操作：
- **CRUD操作**: 插入、更新、保存、删除、查询
- **条件查询**: 按字段值查询、范围查询、模糊查询
- **统计功能**: 计数、条件计数

### 3. 复杂查询
- 使用 `qx_query` 构建复杂查询条件
- 支持多条件组合 (AND/OR)
- 支持排序和限制结果数量
- 支持范围查询和模糊匹配

## 编译和运行

### 前置要求
- Qt 5.x 或更高版本
- QxOrm 1.4.8 (位于 `D:\QxOrm-1.4.8\QxOrm-1.4.8`)
- 支持 C++17 的编译器

### 编译步骤

#### 使用 qmake
```bash
cd QxOrmQuery
qmake QxOrmQuery.pro
make
```

#### 使用 Qt Creator
1. 打开 `QxOrmQuery.pro`
2. 配置项目
3. 点击构建

### 运行
编译后的可执行文件位于 `output` 目录下：
```bash
./output/QxOrmQuery
```

## 使用示例

### 1. 初始化数据库
```cpp
#include "database/DatabaseManager.h"

// 初始化SQLite数据库
DatabaseManager::instance().initialize("mydb.db");
```

### 2. 插入数据
```cpp
#include "models/User.h"
#include "dao/UserDao.h"

// 创建用户
User user(0, "张三", "zhangsan@example.com", 25, true);

// 插入数据库
UserDao::insert(user);
// 插入后user.id()会自动更新为数据库生成的ID
```

### 3. 查询数据
```cpp
// 根据ID查询
User user;
UserDao::fetchById(1, user);

// 查询所有
QList<User> allUsers = UserDao::fetchAll();

// 条件查询
QList<User> activeUsers = UserDao::fetchActiveUsers();

// 范围查询
QList<User> ageUsers = UserDao::fetchByAgeRange(20, 30);
```

### 4. 更新数据
```cpp
User user;
UserDao::fetchById(1, user);
user.setAge(26);
UserDao::update(user);
```

### 5. 删除数据
```cpp
UserDao::remove(1);
```

### 6. 复杂查询
```cpp
#include <QxOrm.h>

// 构建查询条件
qx_query query;
query.where("age").isGreaterThan(20)
     .and_("is_active").isEqualTo(1)
     .orderAsc("name");

QList<User> users;
qx::dao::fetch_by_query(query, users);
```

## QxOrm 常用API

### DAO 函数
- `qx::dao::insert(obj)` - 插入对象
- `qx::dao::update(obj)` - 更新对象
- `qx::dao::save(obj)` - 保存对象(插入或更新)
- `qx::dao::delete_by_id(obj)` - 根据ID删除
- `qx::dao::fetch_by_id(obj)` - 根据ID查询
- `qx::dao::fetch_all(list)` - 查询所有
- `qx::dao::fetch_by_query(query, list)` - 条件查询
- `qx::dao::count<T>()` - 统计数量

### 查询构建器 (qx_query)
- `where(field)` - 设置查询字段
- `isEqualTo(value)` - 等于
- `isNotEqualTo(value)` - 不等于
- `isGreaterThan(value)` - 大于
- `isGreaterThanOrEqualTo(value)` - 大于等于
- `isLessThan(value)` - 小于
- `isLessThanOrEqualTo(value)` - 小于等于
- `like(pattern)` - 模糊匹配
- `in(list)` - IN查询
- `and_(field)` - AND条件
- `or_(field)` - OR条件
- `orderAsc(field)` - 升序排序
- `limit(n)` - 限制结果数量

## 注意事项

1. **数据库表名**: 使用 `t.setName("table_name")` 设置
2. **主键**: 使用 `QX_REGISTER_PRIMARY_KEY` 宏注册
3. **字段映射**: 在 `register_class` 函数中定义
4. **SQLite关键字**: 订单表使用 `[order]` 避免关键字冲突
5. **中文注释**: 所有代码注释使用中文

## 数据库切换

### 支持的数据库类型
- **SQLite** - 嵌入式数据库，无需服务器
- **MySQL** - MySQL/MariaDB数据库
- **Oracle** - Oracle数据库
- **PostgreSQL** - PostgreSQL数据库
- **ODBC** - 通用ODBC连接

### 切换数据库方法

#### 方法1: 使用配置文件（推荐）
```cpp
#include "database/DatabaseConfigReader.h"

// 从配置文件读取
DatabaseConfig config = DatabaseConfigReader::readFromFile("database_config.ini");
DatabaseManager::instance().initialize(config);
```

配置文件示例（`database_config.ini`）：
```ini
[General]
current_database = mysql  # 可选: sqlite, mysql, oracle, postgresql

[MySQL]
host = localhost
port = 3306
database = mydb
username = root
password = 123456
```

#### 方法2: 直接配置
```cpp
// SQLite
DatabaseConfig config;
config.type = DatabaseType::SQLite;
config.databaseName = "mydb.db";

// MySQL
config.type = DatabaseType::MySQL;
config.hostName = "localhost";
config.port = 3306;
config.databaseName = "mydb";
config.userName = "root";
config.password = "123456";

// Oracle
config.type = DatabaseType::Oracle;
config.hostName = "oracle-server";
config.port = 1521;
config.databaseName = "ORCL";  // 服务名
config.userName = "scott";
config.password = "tiger";

// 初始化
DatabaseManager::instance().initialize(config);
```

### 详细文档
- [数据库切换完整指南](DatabaseSwitch.md)
- [数据库切换示例代码](DatabaseSwitchExample.cpp)

## 扩展建议

1. 添加更多数据模型和关系映射
2. 实现事务处理
3. 添加数据验证逻辑
4. ~~支持多数据库类型(MySQL、PostgreSQL等)~~ ✅ 已实现
5. 添加单元测试框架

## 参考资料

- [QxOrm 官方文档](http://www.qxorm.com/)
- QxOrm 本地文档: `D:\QxOrm-1.4.8\QxOrm-1.4.8\doc`
- QxOrm 示例代码: `D:\QxOrm-1.4.8\QxOrm-1.4.8\test`
