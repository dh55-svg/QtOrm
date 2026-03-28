/**
 * @file UserDao.cpp
 * @brief 用户数据访问对象实现
 * @details 实现用户表的所有数据库操作
 */

#include "UserDao.h"
#include "../database/DatabaseManager.h"
#include <QDebug>

// =====================================================
// CRUD 基础操作
// =====================================================

bool UserDao::insert(User& user)
{
    QSqlError err = qx::dao::insert(user);
    if (err.isValid()) {
        qDebug() << "插入用户失败:" << err.text();
        return false;
    }
    qDebug() << "插入用户成功, ID:" << user.id();
    return true;
}

bool UserDao::update(const User& user)
{
    QSqlError err = qx::dao::update(user);
    if (err.isValid()) {
        qDebug() << "更新用户失败:" << err.text();
        return false;
    }
    qDebug() << "更新用户成功, ID:" << user.id();
    return true;
}

bool UserDao::save(User& user)
{
    QSqlError err = qx::dao::save(user);
    if (err.isValid()) {
        qDebug() << "保存用户失败:" << err.text();
        return false;
    }
    qDebug() << "保存用户成功, ID:" << user.id();
    return true;
}

bool UserDao::remove(long id)
{
    User user;
    user.setId(id);
    QSqlError err = qx::dao::delete_by_id(user);
    if (err.isValid()) {
        qDebug() << "删除用户失败:" << err.text();
        return false;
    }
    qDebug() << "删除用户成功, ID:" << id;
    return true;
}

bool UserDao::fetchById(long id, User& user)
{
    user.setId(id);
    QSqlError err = qx::dao::fetch_by_id(user);
    if (err.isValid()) {
        qDebug() << "查询用户失败:" << err.text();
        return false;
    }
    return true;
}

// =====================================================
// 查询操作
// =====================================================

QList<User> UserDao::fetchAll()
{
    QList<User> userList;
    QSqlError err = qx::dao::fetch_all(userList);
    if (err.isValid()) {
        qDebug() << "查询所有用户失败:" << err.text();
    }
    return userList;
}

QList<User> UserDao::fetchByName(const QString& name)
{
    QList<User> userList;

    // 使用查询条件
    qx_query query;
    query.where("name").like(QString("%%1%").arg(name));

    QSqlError err = qx::dao::fetch_by_query(query, userList);
    if (err.isValid()) {
        qDebug() << "根据名称查询用户失败:" << err.text();
    }
    return userList;
}

QList<User> UserDao::fetchActiveUsers()
{
    QList<User> userList;

    // 查询活跃用户
    qx_query query;
    query.where("is_active").isEqualTo(1);

    QSqlError err = qx::dao::fetch_by_query(query, userList);
    if (err.isValid()) {
        qDebug() << "查询活跃用户失败:" << err.text();
    }
    return userList;
}

QList<User> UserDao::fetchByAgeRange(int minAge, int maxAge)
{
    QList<User> userList;

    // 年龄范围查询
    qx_query query;
    query.where("age").isGreaterThanOrEqualTo(minAge)
         .and_("age").isLessThanOrEqualTo(maxAge);

    QSqlError err = qx::dao::fetch_by_query(query, userList);
    if (err.isValid()) {
        qDebug() << "根据年龄范围查询用户失败:" << err.text();
    }
    return userList;
}

// =====================================================
// 统计操作
// =====================================================

long UserDao::count()
{
    return qx::dao::count<User>();
}

long UserDao::countActive()
{
    qx_query query;
    query.where("is_active").isEqualTo(1);
    return qx::dao::count<User>(query);
}
