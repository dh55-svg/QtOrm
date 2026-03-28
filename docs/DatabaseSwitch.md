# QxOrm 数据库切换指南

本文档详细说明如何在QxOrm中切换数据库类型，以MySQL切换到Oracle为例。

## 一、QxOrm支持的数据库类型

QxOrm通过Qt的SQL模块支持多种数据库：

| 数据库类型 | 驱动名称 | 说明 |
|-----------|---------|------|
| SQLite | QSQLITE | 轻入式数据库，无需服务器 |
| MySQL | QMYSQL | MySQL/MariaDB |
| PostgreSQL | QPSQL | PostgreSQL |
| Oracle | QOCI | Oracle Database |
| ODBC | QODBC | 通用ODBC连接 |
| SQL Server | QODBC | 通过ODBC连接 |

## 二、数据库连接配置

### 1. SQLite 配置（当前使用）

```cpp
// SQLite 数据库连接
QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
db.setDatabaseName("mydb.db");  // 数据库文件路径
```

### 2. MySQL 配置

```cpp
// MySQL 数据库连接
QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
db.setHostName("localhost");       // 服务器地址
db.setPort(3306);                  // 端口号
db.setDatabaseName("mydb");        // 数据库名
db.setUserName("root");            // 用户名
db.setPassword("123456");          // 密码
```

### 3. Oracle 配置

```cpp
// Oracle 数据库连接
QSqlDatabase db = QSqlDatabase::addDatabase("QOCI");
db.setHostName("localhost");       // 服务器地址
db.setPort(1521);                  // Oracle默认端口
db.setDatabaseName("ORCL");        // Oracle服务名/SID
db.setUserName("scott");           // 用户名
db.setPassword("tiger");           // 密码
```

### 4. Oracle 通过ODBC连接

```cpp
// Oracle ODBC连接
QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
db.setDatabaseName("DRIVER={Oracle in OraDb11g_home1};SERVER=localhost;PORT=1521;SID=ORCL;");
db.setUserName("scott");
db.setPassword("tiger");
```

## 三、修改DatabaseManager类

### 修改后的DatabaseManager.h

```cpp
/**
 * @file DatabaseManager.h
 * @brief 数据库管理类 - 支持多数据库类型
 */

#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

/**
 * @enum DatabaseType
 * @brief 数据库类型枚举
 */
enum class DatabaseType
{
    SQLite,     // SQLite数据库
    MySQL,      // MySQL数据库
    Oracle,     // Oracle数据库
    PostgreSQL  // PostgreSQL数据库
};

/**
 * @struct DatabaseConfig
 * @brief 数据库配置结构体
 */
struct DatabaseConfig
{
    DatabaseType type = DatabaseType::SQLite;
    QString hostName = "localhost";
    int port = 0;
    QString databaseName;
    QString userName;
    QString password;
    QString connectionName = "qt_connection";
};

class DatabaseManager
{
public:
    static DatabaseManager& instance();

    /**
     * @brief 初始化数据库连接（使用配置结构体）
     * @param config 数据库配置
     * @return 成功返回true
     */
    bool initialize(const DatabaseConfig& config);

    /**
     * @brief 初始化SQLite数据库
     * @param dbPath 数据库文件路径
     * @return 成功返回true
     */
    bool initializeSQLite(const QString& dbPath);

    /**
     * @brief 初始化MySQL数据库
     * @param host 主机地址
     * @param port 端口号
     * @param dbName 数据库名
     * @param user 用户名
     * @param password 密码
     * @return 成功返回true
     */
    bool initializeMySQL(const QString& host, int port,
                        const QString& dbName,
                        const QString& user,
                        const QString& password);

    /**
     * @brief 初始化Oracle数据库
     * @param host 主机地址
     * @param port 端口号（默认1521）
     * @param serviceName Oracle服务名
     * @param user 用户名
     * @param password 密码
     * @return 成功返回true
     */
    bool initializeOracle(const QString& host, int port,
                         const QString& serviceName,
                         const QString& user,
                         const QString& password);

    void close();
    QSqlDatabase database() const;
    bool isConnected() const;
    QString lastError() const;
    bool createTables();

private:
    DatabaseManager();
    ~DatabaseManager();

    /**
     * @brief 获取数据库驱动名称
     * @param type 数据库类型
     * @return 驱动名称字符串
     */
    QString getDriverName(DatabaseType type);

    QSqlDatabase m_db;
    QString m_lastError;
    bool m_connected;
    DatabaseType m_dbType;  // 当前数据库类型
};

#endif // DATABASEMANAGER_H
```

### 修改后的DatabaseManager.cpp

```cpp
/**
 * @file DatabaseManager.cpp
 * @brief 数据库管理类实现 - 支持多数据库类型
 */

#include "DatabaseManager.h"
#include <QSqlError>
#include <QDebug>

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

DatabaseManager::DatabaseManager()
    : m_connected(false), m_dbType(DatabaseType::SQLite)
{
}

DatabaseManager::~DatabaseManager()
{
    close();
}

// =====================================================
// 获取数据库驱动名称
// =====================================================

QString DatabaseManager::getDriverName(DatabaseType type)
{
    switch (type) {
        case DatabaseType::SQLite:
            return "QSQLITE";
        case DatabaseType::MySQL:
            return "QMYSQL";
        case DatabaseType::Oracle:
            return "QOCI";
        case DatabaseType::PostgreSQL:
            return "QPSQL";
        default:
            return "QSQLITE";
    }
}

// =====================================================
// 通用初始化方法
// =====================================================

bool DatabaseManager::initialize(const DatabaseConfig& config)
{
    if (m_connected) {
        close();
    }

    // 获取驱动名称
    QString driver = getDriverName(config.type);

    // 添加数据库驱动
    m_db = QSqlDatabase::addDatabase(driver, config.connectionName);
    m_dbType = config.type;

    // 根据数据库类型设置连接参数
    switch (config.type) {
        case DatabaseType::SQLite:
            // SQLite只需要数据库文件路径
            m_db.setDatabaseName(config.databaseName);
            break;

        case DatabaseType::MySQL:
        case DatabaseType::Oracle:
        case DatabaseType::PostgreSQL:
            // 这些数据库需要完整的连接信息
            m_db.setHostName(config.hostName);
            m_db.setPort(config.port);
            m_db.setDatabaseName(config.databaseName);
            m_db.setUserName(config.userName);
            m_db.setPassword(config.password);
            break;
    }

    // 尝试打开数据库
    if (!m_db.open()) {
        m_lastError = QString("无法打开数据库: %1").arg(m_db.lastError().text());
        qDebug() << m_lastError;
        return false;
    }

    m_connected = true;
    qDebug() << "数据库连接成功:" << driver << "-" << config.databaseName;

    // 创建数据表
    if (!createTables()) {
        return false;
    }

    return true;
}

// =====================================================
// SQLite 初始化
// =====================================================

bool DatabaseManager::initializeSQLite(const QString& dbPath)
{
    DatabaseConfig config;
    config.type = DatabaseType::SQLite;
    config.databaseName = dbPath;
    return initialize(config);
}

// =====================================================
// MySQL 初始化
// =====================================================

bool DatabaseManager::initializeMySQL(const QString& host, int port,
                                     const QString& dbName,
                                     const QString& user,
                                     const QString& password)
{
    DatabaseConfig config;
    config.type = DatabaseType::MySQL;
    config.hostName = host;
    config.port = port;
    config.databaseName = dbName;
    config.userName = user;
    config.password = password;
    return initialize(config);
}

// =====================================================
// Oracle 初始化
// =====================================================

bool DatabaseManager::initializeOracle(const QString& host, int port,
                                      const QString& serviceName,
                                      const QString& user,
                                      const QString& password)
{
    DatabaseConfig config;
    config.type = DatabaseType::Oracle;
    config.hostName = host;
    config.port = port > 0 ? port : 1521;  // Oracle默认端口1521
    config.databaseName = serviceName;
    config.userName = user;
    config.password = password;
    return initialize(config);
}

// 其他方法保持不变...
void DatabaseManager::close()
{
    if (m_connected && m_db.isOpen()) {
        QString connectionName = m_db.connectionName();
        m_db.close();
        m_db = QSqlDatabase();
        QSqlDatabase::removeDatabase(connectionName);
        m_connected = false;
        qDebug() << "数据库连接已关闭";
    }
}

QSqlDatabase DatabaseManager::database() const
{
    return m_db;
}

bool DatabaseManager::isConnected() const
{
    return m_connected && m_db.isOpen();
}

QString DatabaseManager::lastError() const
{
    return m_lastError;
}
```

## 四、使用示例

### 示例1：使用SQLite（默认）

```cpp
#include "database/DatabaseManager.h"

// 方式1：使用便捷方法
DatabaseManager::instance().initializeSQLite("mydb.db");

// 方式2：使用配置结构体
DatabaseConfig config;
config.type = DatabaseType::SQLite;
config.databaseName = "mydb.db";
DatabaseManager::instance().initialize(config);
```

### 示例2：使用MySQL

```cpp
#include "database/DatabaseManager.h"

// 方式1：使用便捷方法
DatabaseManager::instance().initializeMySQL(
    "localhost",    // 主机地址
    3306,           // 端口号
    "mydb",         // 数据库名
    "root",         // 用户名
    "123456"        // 密码
);

// 方式2：使用配置结构体
DatabaseConfig config;
config.type = DatabaseType::MySQL;
config.hostName = "192.168.1.100";
config.port = 3306;
config.databaseName = "production_db";
config.userName = "appuser";
config.password = "securepass";
DatabaseManager::instance().initialize(config);
```

### 示例3：使用Oracle

```cpp
#include "database/DatabaseManager.h"

// 方式1：使用便捷方法
DatabaseManager::instance().initializeOracle(
    "192.168.1.50",     // 主机地址
    1521,               // 端口号
    "ORCL",             // Oracle服务名
    "scott",            // 用户名
    "tiger"             // 密码
);

// 方式2：使用配置结构体
DatabaseConfig config;
config.type = DatabaseType::Oracle;
config.hostName = "oracle.example.com";
config.port = 1521;
config.databaseName = "PROD";  // 服务名
config.userName = "app_user";
config.password = "oracle123";
DatabaseManager::instance().initialize(config);
```

## 五、注意事项

### 1. Oracle驱动安装

Oracle数据库需要安装Oracle客户端和Qt的OCI驱动：

**Windows:**
```bash
# 1. 安装Oracle Instant Client
# 下载地址: https://www.oracle.com/database/technologies/instant-client-downloads.html

# 2. 编译Qt OCI驱动
cd %QTDIR%\Src\qtbase\src\plugins\sqldrivers\oci
qmake oci.pro
nmake

# 3. 将编译好的qsqloci.dll复制到Qt插件目录
```

**Linux:**
```bash
# 1. 安装Oracle Instant Client
sudo apt-get install libaio1
# 下载并解压instantclient-basic-linux

# 2. 设置环境变量
export LD_LIBRARY_PATH=/path/to/instantclient:$LD_LIBRARY_PATH

# 3. 编译Qt OCI驱动
cd $QTDIR/Src/qtbase/src/plugins/sqldrivers/oci
qmake oci.pro
make
```

### 2. SQL语法差异

不同数据库的SQL语法有差异，需要注意：

| 特性 | MySQL | Oracle | SQLite |
|-----|-------|--------|--------|
| 自增主键 | AUTO_INCREMENT | SEQUENCE + TRIGGER | AUTOINCREMENT |
| 字符串连接 | CONCAT() | \|\| | \|\| |
| 日期函数 | NOW() | SYSDATE | datetime('now') |
| 布尔类型 | TINYINT(1) | NUMBER(1) | INTEGER |
| 分页 | LIMIT offset, count | ROWNUM | LIMIT count OFFSET offset |

### 3. QxOrm自动处理

QxOrm会自动处理大部分数据库差异：
- 自动生成适合当前数据库的SQL语句
- 自动处理数据类型转换
- 自动处理主键生成策略

但某些数据库特定功能仍需手动处理。

### 4. 连接池配置

对于生产环境，建议配置连接池：

```cpp
// 在QxOrm配置中设置
qx::QxSqlDatabase::setParameter("database.type", "oracle");
qx::QxSqlDatabase::setParameter("database.host", "localhost");
qx::QxSqlDatabase::setParameter("database.port", 1521);
qx::QxSqlDatabase::setParameter("database.name", "ORCL");
qx::QxSqlDatabase::setParameter("database.user", "scott");
qx::QxSqlDatabase::setParameter("database.pwd", "tiger");

// 设置连接池参数
qx::QxSqlDatabase::setDatabasePoolMaxSize(10);  // 最大连接数
```

## 六、完整切换示例

从MySQL切换到Oracle的完整步骤：

```cpp
// 原MySQL配置
/*
DatabaseManager::instance().initializeMySQL(
    "localhost", 3306, "mydb", "root", "123456"
);
*/

// 切换到Oracle配置
DatabaseManager::instance().initializeOracle(
    "oracle-server",    // Oracle服务器地址
    1521,               // Oracle端口
    "PRODDB",           // Oracle服务名
    "app_user",         // Oracle用户名
    "secure_password"   // Oracle密码
);

// 业务代码无需修改，QxOrm会自动适配
User user;
UserDao::fetchById(1, user);  // 自动使用Oracle连接
```

## 七、故障排查

### 常见问题

1. **驱动未找到**
   ```
   QSqlDatabase: QOCI driver not loaded
   ```
   解决：安装Oracle客户端并编译Qt OCI驱动

2. **连接失败**
   ```
   ORA-12154: TNS:could not resolve the connect identifier
   ```
   解决：检查服务名配置，确保Oracle监听器运行

3. **认证失败**
   ```
   ORA-01017: invalid username/password
   ```
   解决：验证用户名和密码

4. **端口错误**
   ```
   ORA-12541: TNS:no listener
   ```
   解决：确认端口号正确（默认1521）

### 调试方法

```cpp
// 打印可用的数据库驱动
qDebug() << "可用驱动:" << QSqlDatabase::drivers();

// 打印连接详情
if (!m_db.open()) {
    qDebug() << "连接失败:" << m_db.lastError().text();
    qDebug() << "驱动错误:" << m_db.lastError().driverText();
    qDebug() << "数据库错误:" << m_db.lastError().databaseText();
}
```
