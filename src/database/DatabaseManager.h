/**
 * @file DatabaseManager.h
 * @brief 数据库管理类
 * @details 提供数据库连接、初始化和通用操作功能
 */

#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>

/**
 * @class DatabaseManager
 * @brief 数据库管理单例类
 * @details 负责数据库连接管理、表创建和通用数据库操作
 */
class DatabaseManager
{
public:
    /**
     * @brief 获取单例实例
     * @return DatabaseManager引用
     */
    static DatabaseManager& instance();

    /**
     * @brief 初始化数据库连接
     * @param dbPath 数据库文件路径
     * @return 成功返回true，失败返回false
     */
    bool initialize(const QString& dbPath = "qxorm_test.db");

    /**
     * @brief 关闭数据库连接
     */
    void close();

    /**
     * @brief 获取数据库连接
     * @return QSqlDatabase对象
     */
    QSqlDatabase database() const;

    /**
     * @brief 创建所有数据表
     * @return 成功返回true，失败返回false
     */
    bool createTables();

    /**
     * @brief 检查数据库是否已连接
     * @return 已连接返回true，否则返回false
     */
    bool isConnected() const;

    /**
     * @brief 获取最后的错误信息
     * @return 错误信息字符串
     */
    QString lastError() const;

    // 禁用拷贝构造和赋值
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

private:
    // 私有构造函数
    DatabaseManager();
    ~DatabaseManager();

    /**
     * @brief 创建用户表
     * @return 成功返回true，失败返回false
     */
    bool createUserTable();

    /**
     * @brief 创建产品表
     * @return 成功返回true，失败返回false
     */
    bool createProductTable();

    /**
     * @brief 创建订单表
     * @return 成功返回true，失败返回false
     */
    bool createOrderTable();

    QSqlDatabase m_db;          // 数据库连接对象
    QString m_lastError;        // 最后的错误信息
    bool m_connected;           // 连接状态标志
};

#endif // DATABASEMANAGER_H
