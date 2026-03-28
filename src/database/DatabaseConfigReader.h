/**
 * @file DatabaseConfigReader.h
 * @brief 数据库配置文件读取类
 * @details 从INI配置文件读取数据库连接参数
 */

#ifndef DATABASECONFIGREADER_H
#define DATABASECONFIGREADER_H

#include "DatabaseConfig.h"
#include <QSettings>
#include <QFile>

/**
 * @class DatabaseConfigReader
 * @brief 数据库配置读取类
 * @details 从INI文件读取数据库配置并返回DatabaseConfig对象
 */
class DatabaseConfigReader
{
public:
    /**
     * @brief 从INI文件读取数据库配置
     * @param configFilePath 配置文件路径
     * @return DatabaseConfig对象
     */
    static DatabaseConfig readFromFile(const QString& configFilePath)
    {
        // 检查文件是否存在
        if (!QFile::exists(configFilePath)) {
            qWarning() << "配置文件不存在:" << configFilePath;
            return DatabaseConfig();  // 返回默认配置
        }

        QSettings settings(configFilePath, QSettings::IniFormat);

        // 读取当前使用的数据库类型
        settings.beginGroup("General");
        QString dbType = settings.value("current_database", "sqlite").toString().toLower();
        settings.endGroup();

        // 根据类型读取对应配置
        DatabaseConfig config;

        if (dbType == "sqlite") {
            config = readSQLiteConfig(settings);
        } else if (dbType == "mysql") {
            config = readMySQLConfig(settings);
        } else if (dbType == "oracle") {
            config = readOracleConfig(settings);
        } else if (dbType == "postgresql") {
            config = readPostgreSQLConfig(settings);
        } else if (dbType == "odbc") {
            config = readODBCConfig(settings);
        } else {
            qWarning() << "未知的数据库类型:" << dbType << ", 使用SQLite";
            config = readSQLiteConfig(settings);
        }

        return config;
    }

    /**
     * @brief 创建默认配置文件
     * @param configFilePath 配置文件路径
     */
    static void createDefaultConfigFile(const QString& configFilePath)
    {
        QSettings settings(configFilePath, QSettings::IniFormat);

        // General配置
        settings.beginGroup("General");
        settings.setValue("current_database", "sqlite");
        settings.endGroup();

        // SQLite配置
        settings.beginGroup("SQLite");
        settings.setValue("database_path", "qxorm_test.db");
        settings.setValue("in_memory", false);
        settings.endGroup();

        // MySQL配置
        settings.beginGroup("MySQL");
        settings.setValue("host", "localhost");
        settings.setValue("port", 3306);
        settings.setValue("database", "qxorm_db");
        settings.setValue("username", "root");
        settings.setValue("password", "123456");
        settings.endGroup();

        // Oracle配置
        settings.beginGroup("Oracle");
        settings.setValue("host", "localhost");
        settings.setValue("port", 1521);
        settings.setValue("service_name", "ORCL");
        settings.setValue("username", "scott");
        settings.setValue("password", "tiger");
        settings.endGroup();

        settings.sync();
        qDebug() << "默认配置文件已创建:" << configFilePath;
    }

private:
    /**
     * @brief 读取SQLite配置
     */
    static DatabaseConfig readSQLiteConfig(QSettings& settings)
    {
        DatabaseConfig config;
        config.type = DatabaseType::SQLite;

        settings.beginGroup("SQLite");
        config.databaseName = settings.value("database_path", "qxorm_test.db").toString();
        settings.endGroup();

        return config;
    }

    /**
     * @brief 读取MySQL配置
     */
    static DatabaseConfig readMySQLConfig(QSettings& settings)
    {
        DatabaseConfig config;
        config.type = DatabaseType::MySQL;

        settings.beginGroup("MySQL");
        config.hostName = settings.value("host", "localhost").toString();
        config.port = settings.value("port", 3306).toInt();
        config.databaseName = settings.value("database", "qxorm_db").toString();
        config.userName = settings.value("username", "root").toString();
        config.password = settings.value("password").toString();
        settings.endGroup();

        return config;
    }

    /**
     * @brief 读取Oracle配置
     */
    static DatabaseConfig readOracleConfig(QSettings& settings)
    {
        DatabaseConfig config;
        config.type = DatabaseType::Oracle;

        settings.beginGroup("Oracle");
        config.hostName = settings.value("host", "localhost").toString();
        config.port = settings.value("port", 1521).toInt();
        config.databaseName = settings.value("service_name", "ORCL").toString();
        config.userName = settings.value("username", "scott").toString();
        config.password = settings.value("password").toString();
        settings.endGroup();

        return config;
    }

    /**
     * @brief 读取PostgreSQL配置
     */
    static DatabaseConfig readPostgreSQLConfig(QSettings& settings)
    {
        DatabaseConfig config;
        config.type = DatabaseType::PostgreSQL;

        settings.beginGroup("PostgreSQL");
        config.hostName = settings.value("host", "localhost").toString();
        config.port = settings.value("port", 5432).toInt();
        config.databaseName = settings.value("database", "qxorm_db").toString();
        config.userName = settings.value("username", "postgres").toString();
        config.password = settings.value("password").toString();
        settings.endGroup();

        return config;
    }

    /**
     * @brief 读取ODBC配置
     */
    static DatabaseConfig readODBCConfig(QSettings& settings)
    {
        DatabaseConfig config;
        config.type = DatabaseType::ODBC;

        settings.beginGroup("ODBC");
        config.databaseName = settings.value("dsn").toString();
        config.userName = settings.value("username").toString();
        config.password = settings.value("password").toString();
        settings.endGroup();

        return config;
    }
};

#endif // DATABASECONFIGREADER_H
