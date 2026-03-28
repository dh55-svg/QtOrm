/**
 * @file DatabaseConfig.h
 * @brief 数据库配置枚举和结构体定义
 * @details 定义支持的数据库类型和配置参数
 */

#ifndef DATABASECONFIG_H
#define DATABASECONFIG_H

#include <QString>

/**
 * @enum DatabaseType
 * @brief 支持的数据库类型枚举
 */
enum class DatabaseType
{
    SQLite,      // SQLite嵌入式数据库
    MySQL,       // MySQL/MariaDB数据库
    Oracle,      // Oracle数据库
    PostgreSQL,  // PostgreSQL数据库
    ODBC         // ODBC通用连接
};

/**
 * @struct DatabaseConfig
 * @brief 数据库连接配置结构体
 * @details 包含数据库连接所需的所有参数
 */
struct DatabaseConfig
{
    // 数据库类型
    DatabaseType type = DatabaseType::SQLite;

    // 连接参数
    QString hostName = "localhost";     // 主机地址
    int port = 0;                       // 端口号（0表示使用默认端口）
    QString databaseName;               // 数据库名/服务名/文件路径
    QString userName;                   // 用户名
    QString password;                   // 密码
    QString connectionName = "qxorm_connection";  // 连接名称

    // 连接选项
    int connectTimeout = 30;            // 连接超时（秒）
    bool autoReconnect = true;          // 自动重连

    /**
     * @brief 获取默认端口号
     * @return 对应数据库类型的默认端口
     */
    int getDefaultPort() const
    {
        switch (type) {
            case DatabaseType::MySQL:
                return 3306;
            case DatabaseType::Oracle:
                return 1521;
            case DatabaseType::PostgreSQL:
                return 5432;
            default:
                return 0;
        }
    }

    /**
     * @brief 获取实际使用的端口号
     * @return 如果port为0则返回默认端口，否则返回设置的端口
     */
    int getActualPort() const
    {
        return port > 0 ? port : getDefaultPort();
    }

    /**
     * @brief 获取数据库驱动名称
     * @return Qt SQL驱动名称字符串
     */
    QString getDriverName() const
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
            case DatabaseType::ODBC:
                return "QODBC";
            default:
                return "QSQLITE";
        }
    }

    /**
     * @brief 获取数据库类型显示名称
     * @return 数据库类型的中文名称
     */
    QString getTypeDisplayName() const
    {
        switch (type) {
            case DatabaseType::SQLite:
                return "SQLite";
            case DatabaseType::MySQL:
                return "MySQL";
            case DatabaseType::Oracle:
                return "Oracle";
            case DatabaseType::PostgreSQL:
                return "PostgreSQL";
            case DatabaseType::ODBC:
                return "ODBC";
            default:
                return "未知";
        }
    }
};

#endif // DATABASECONFIG_H
