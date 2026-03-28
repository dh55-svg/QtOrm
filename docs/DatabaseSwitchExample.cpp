/**
 * @file DatabaseSwitchExample.cpp
 * @brief 数据库切换使用示例
 * @details 演示如何在QxOrm中切换不同的数据库类型
 */

#include <QCoreApplication>
#include <QDebug>

#include "database/DatabaseConfig.h"
#include "database/DatabaseConfigReader.h"
#include "database/DatabaseManager.h"
#include "models/User.h"
#include "dao/UserDao.h"

// =====================================================
// 示例函数声明
// =====================================================

void example1_useSQLite();              // 示例1: 使用SQLite
void example2_useMySQL();               // 示例2: 使用MySQL
void example3_useOracle();              // 示例3: 使用Oracle
void example4_useConfigFile();          // 示例4: 使用配置文件
void example5_switchDatabase();         // 示例5: 动态切换数据库

// =====================================================
// 主函数
// =====================================================

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    qDebug() << "========================================";
    qDebug() << "QxOrm 数据库切换示例";
    qDebug() << "========================================\n";

    // 运行示例
    example1_useSQLite();
    example4_useConfigFile();

    return 0;
}

// =====================================================
// 示例1: 使用SQLite数据库
// =====================================================

void example1_useSQLite()
{
    qDebug() << "【示例1】使用SQLite数据库";
    qDebug() << "----------------------------------------";

    // 方式1: 直接使用DatabaseConfig结构体
    DatabaseConfig config;
    config.type = DatabaseType::SQLite;
    config.databaseName = "test_sqlite.db";

    qDebug() << "数据库类型:" << config.getTypeDisplayName();
    qDebug() << "驱动名称:" << config.getDriverName();
    qDebug() << "数据库文件:" << config.databaseName;

    // 初始化数据库
    if (DatabaseManager::instance().initialize(config)) {
        qDebug() << "SQLite数据库连接成功!\n";

        // 执行一些操作
        User user(0, "测试用户", "test@example.com", 25, true);
        UserDao::insert(user);
        qDebug() << "插入用户成功, ID:" << user.id() << "\n";

        // 关闭连接
        DatabaseManager::instance().close();
    } else {
        qDebug() << "连接失败:" << DatabaseManager::instance().lastError() << "\n";
    }
}

// =====================================================
// 示例2: 使用MySQL数据库
// =====================================================

void example2_useMySQL()
{
    qDebug() << "【示例2】使用MySQL数据库";
    qDebug() << "----------------------------------------";

    // 配置MySQL连接
    DatabaseConfig config;
    config.type = DatabaseType::MySQL;
    config.hostName = "localhost";
    config.port = 3306;
    config.databaseName = "qxorm_db";
    config.userName = "root";
    config.password = "123456";

    qDebug() << "数据库类型:" << config.getTypeDisplayName();
    qDebug() << "驱动名称:" << config.getDriverName();
    qDebug() << "服务器:" << config.hostName << ":" << config.getActualPort();
    qDebug() << "数据库:" << config.databaseName;

    // 初始化数据库
    if (DatabaseManager::instance().initialize(config)) {
        qDebug() << "MySQL数据库连接成功!\n";
        DatabaseManager::instance().close();
    } else {
        qDebug() << "连接失败:" << DatabaseManager::instance().lastError();
        qDebug() << "提示: 请确保MySQL服务已启动且配置正确\n";
    }
}

// =====================================================
// 示例3: 使用Oracle数据库
// =====================================================

void example3_useOracle()
{
    qDebug() << "【示例3】使用Oracle数据库";
    qDebug() << "----------------------------------------";

    // 配置Oracle连接
    DatabaseConfig config;
    config.type = DatabaseType::Oracle;
    config.hostName = "192.168.1.100";      // Oracle服务器地址
    config.port = 1521;                      // Oracle端口
    config.databaseName = "ORCL";            // Oracle服务名
    config.userName = "scott";               // 用户名
    config.password = "tiger";               // 密码

    qDebug() << "数据库类型:" << config.getTypeDisplayName();
    qDebug() << "驱动名称:" << config.getDriverName();
    qDebug() << "服务器:" << config.hostName << ":" << config.getActualPort();
    qDebug() << "服务名:" << config.databaseName;

    // 初始化数据库
    if (DatabaseManager::instance().initialize(config)) {
        qDebug() << "Oracle数据库连接成功!\n";
        DatabaseManager::instance().close();
    } else {
        qDebug() << "连接失败:" << DatabaseManager::instance().lastError();
        qDebug() << "提示: 请确保Oracle服务已启动且OCI驱动已安装\n";
    }
}

// =====================================================
// 示例4: 使用配置文件
// =====================================================

void example4_useConfigFile()
{
    qDebug() << "【示例4】使用配置文件切换数据库";
    qDebug() << "----------------------------------------";

    QString configFile = "database_config.ini";

    // 如果配置文件不存在，创建默认配置
    if (!QFile::exists(configFile)) {
        qDebug() << "创建默认配置文件...";
        DatabaseConfigReader::createDefaultConfigFile(configFile);
    }

    // 从配置文件读取数据库配置
    DatabaseConfig config = DatabaseConfigReader::readFromFile(configFile);

    qDebug() << "从配置文件读取的设置:";
    qDebug() << "  数据库类型:" << config.getTypeDisplayName();
    qDebug() << "  驱动名称:" << config.getDriverName();

    if (config.type == DatabaseType::SQLite) {
        qDebug() << "  数据库文件:" << config.databaseName;
    } else {
        qDebug() << "  服务器:" << config.hostName << ":" << config.getActualPort();
        qDebug() << "  数据库:" << config.databaseName;
        qDebug() << "  用户名:" << config.userName;
    }

    // 初始化数据库
    if (DatabaseManager::instance().initialize(config)) {
        qDebug() << "\n数据库连接成功!\n";
        DatabaseManager::instance().close();
    } else {
        qDebug() << "\n连接失败:" << DatabaseManager::instance().lastError() << "\n";
    }
}

// =====================================================
// 示例5: 动态切换数据库
// =====================================================

void example5_switchDatabase()
{
    qDebug() << "【示例5】动态切换数据库";
    qDebug() << "----------------------------------------";

    // 第一步: 使用SQLite
    qDebug() << "\n1. 连接SQLite数据库:";
    DatabaseConfig sqliteConfig;
    sqliteConfig.type = DatabaseType::SQLite;
    sqliteConfig.databaseName = "local_data.db";

    if (DatabaseManager::instance().initialize(sqliteConfig)) {
        qDebug() << "   SQLite连接成功";

        // 执行一些操作
        User user1(0, "本地用户", "local@example.com", 30, true);
        UserDao::insert(user1);
        qDebug() << "   插入用户ID:" << user1.id();

        // 关闭SQLite连接
        DatabaseManager::instance().close();
    }

    // 第二步: 切换到MySQL
    qDebug() << "\n2. 切换到MySQL数据库:";
    DatabaseConfig mysqlConfig;
    mysqlConfig.type = DatabaseType::MySQL;
    mysqlConfig.hostName = "localhost";
    mysqlConfig.port = 3306;
    mysqlConfig.databaseName = "production_db";
    mysqlConfig.userName = "root";
    mysqlConfig.password = "123456";

    if (DatabaseManager::instance().initialize(mysqlConfig)) {
        qDebug() << "   MySQL连接成功";

        // 执行相同的操作（代码无需修改）
        User user2(0, "生产用户", "prod@example.com", 30, true);
        UserDao::insert(user2);
        qDebug() << "   插入用户ID:" << user2.id();

        // 关闭MySQL连接
        DatabaseManager::instance().close();
    } else {
        qDebug() << "   MySQL连接失败（这是正常的，如果MySQL未安装）";
    }

    // 第三步: 切换到Oracle
    qDebug() << "\n3. 切换到Oracle数据库:";
    DatabaseConfig oracleConfig;
    oracleConfig.type = DatabaseType::Oracle;
    oracleConfig.hostName = "oracle-server";
    oracleConfig.port = 1521;
    oracleConfig.databaseName = "PRODDB";
    oracleConfig.userName = "app_user";
    oracleConfig.password = "oracle123";

    if (DatabaseManager::instance().initialize(oracleConfig)) {
        qDebug() << "   Oracle连接成功";

        // 执行相同的操作（代码无需修改）
        User user3(0, "Oracle用户", "oracle@example.com", 30, true);
        UserDao::insert(user3);
        qDebug() << "   插入用户ID:" << user3.id();

        // 关闭Oracle连接
        DatabaseManager::instance().close();
    } else {
        qDebug() << "   Oracle连接失败（这是正常的，如果Oracle未安装）";
    }

    qDebug() << "\n数据库切换演示完成!";
    qDebug() << "注意: 业务代码完全相同，只需修改配置即可切换数据库";
}

// =====================================================
// 实际应用场景示例
// =====================================================

/**
 * 实际应用中，可以这样使用：
 *
 * // 开发环境 - 使用SQLite
 * #ifdef QT_DEBUG
 *     DatabaseConfig config;
 *     config.type = DatabaseType::SQLite;
 *     config.databaseName = "dev_test.db";
 * #else
 * // 生产环境 - 使用MySQL或Oracle
 *     DatabaseConfig config;
 *     config.type = DatabaseType::MySQL;
 *     config.hostName = "prod-db-server";
 *     config.port = 3306;
 *     config.databaseName = "production";
 *     config.userName = "appuser";
 *     config.password = "secure_password";
 * #endif
 *
 * DatabaseManager::instance().initialize(config);
 *
 * // 或者从环境变量读取
 * QString dbType = qEnvironmentVariable("DB_TYPE", "sqlite");
 * QString dbHost = qEnvironmentVariable("DB_HOST", "localhost");
 * QString dbName = qEnvironmentVariable("DB_NAME", "mydb");
 * QString dbUser = qEnvironmentVariable("DB_USER", "root");
 * QString dbPass = qEnvironmentVariable("DB_PASS", "");
 */
