/**
 * @file DatabaseManager.cpp
 * @brief 数据库管理类实现
 * @details 实现数据库连接、初始化和表创建功能
 */

#include "DatabaseManager.h"
#include <QSqlError>
#include <QDateTime>

// =====================================================
// 单例实现
// =====================================================

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

DatabaseManager::DatabaseManager()
    : m_connected(false)
{
}

DatabaseManager::~DatabaseManager()
{
    close();
}

// =====================================================
// 数据库连接管理
// =====================================================

bool DatabaseManager::initialize(const QString& dbPath)
{
    // 如果已连接，先关闭
    if (m_connected) {
        close();
    }

    // 添加SQLite数据库驱动
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(dbPath);

    // 尝试打开数据库
    if (!m_db.open()) {
        m_lastError = QString("无法打开数据库: %1").arg(m_db.lastError().text());
        qDebug() << m_lastError;
        return false;
    }

    m_connected = true;
    qDebug() << "数据库连接成功:" << dbPath;

    // 创建数据表
    if (!createTables()) {
        return false;
    }

    return true;
}

void DatabaseManager::close()
{
    if (m_connected && m_db.isOpen()) {
        m_db.close();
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

// =====================================================
// 表创建
// =====================================================

bool DatabaseManager::createTables()
{
    if (!isConnected()) {
        m_lastError = "数据库未连接";
        return false;
    }

    // 创建所有表
    if (!createUserTable()) return false;
    if (!createProductTable()) return false;
    if (!createOrderTable()) return false;

    qDebug() << "所有数据表创建成功";
    return true;
}

bool DatabaseManager::createUserTable()
{
    QSqlQuery query(m_db);
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS user (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            email TEXT,
            age INTEGER,
            is_active INTEGER DEFAULT 1,
            created_at TEXT DEFAULT CURRENT_TIMESTAMP
        )
    )";

    if (!query.exec(sql)) {
        m_lastError = QString("创建用户表失败: %1").arg(query.lastError().text());
        qDebug() << m_lastError;
        return false;
    }

    qDebug() << "用户表创建成功";
    return true;
}

bool DatabaseManager::createProductTable()
{
    QSqlQuery query(m_db);
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS product (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            description TEXT,
            price REAL,
            stock INTEGER DEFAULT 0,
            category_id INTEGER
        )
    )";

    if (!query.exec(sql)) {
        m_lastError = QString("创建产品表失败: %1").arg(query.lastError().text());
        qDebug() << m_lastError;
        return false;
    }

    qDebug() << "产品表创建成功";
    return true;
}

bool DatabaseManager::createOrderTable()
{
    QSqlQuery query(m_db);
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS [order] (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER,
            product_id INTEGER,
            quantity INTEGER,
            total_price REAL,
            status TEXT DEFAULT 'pending',
            order_date TEXT DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (user_id) REFERENCES user(id),
            FOREIGN KEY (product_id) REFERENCES product(id)
        )
    )";

    if (!query.exec(sql)) {
        m_lastError = QString("创建订单表失败: %1").arg(query.lastError().text());
        qDebug() << m_lastError;
        return false;
    }

    qDebug() << "订单表创建成功";
    return true;
}
