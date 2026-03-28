/**
 * @file UserDao.h
 * @brief 用户数据访问对象
 * @details 提供用户表的CRUD操作和查询功能
 */

#ifndef USERDAO_H
#define USERDAO_H

#include "../models/User.h"
#include <QList>
#include <QxOrm.h>

/**
 * @class UserDao
 * @brief 用户数据访问类
 * @details 封装用户表的所有数据库操作
 */
class UserDao
{
public:
    /**
     * @brief 插入新用户
     * @param user 用户对象
     * @return 成功返回true，失败返回false
     */
    static bool insert(User& user);

    /**
     * @brief 更新用户信息
     * @param user 用户对象
     * @return 成功返回true，失败返回false
     */
    static bool update(const User& user);

    /**
     * @brief 保存用户（插入或更新）
     * @param user 用户对象
     * @return 成功返回true，失败返回false
     */
    static bool save(User& user);

    /**
     * @brief 根据ID删除用户
     * @param id 用户ID
     * @return 成功返回true，失败返回false
     */
    static bool remove(long id);

    /**
     * @brief 根据ID查询用户
     * @param id 用户ID
     * @param user 输出用户对象
     * @return 成功返回true，失败返回false
     */
    static bool fetchById(long id, User& user);

    /**
     * @brief 查询所有用户
     * @return 用户列表
     */
    static QList<User> fetchAll();

    /**
     * @brief 根据名称模糊查询用户
     * @param name 用户名（支持模糊匹配）
     * @return 用户列表
     */
    static QList<User> fetchByName(const QString& name);

    /**
     * @brief 查询活跃用户
     * @return 活跃用户列表
     */
    static QList<User> fetchActiveUsers();

    /**
     * @brief 根据年龄范围查询用户
     * @param minAge 最小年龄
     * @param maxAge 最大年龄
     * @return 用户列表
     */
    static QList<User> fetchByAgeRange(int minAge, int maxAge);

    /**
     * @brief 统计用户总数
     * @return 用户数量
     */
    static long count();

    /**
     * @brief 统计活跃用户数量
     * @return 活跃用户数量
     */
    static long countActive();
};

#endif // USERDAO_H
