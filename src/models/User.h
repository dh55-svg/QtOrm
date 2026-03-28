/**
 * @file User.h
 * @brief 用户数据模型类
 * @details 定义用户表的ORM映射，包含用户基本信息
 */

#ifndef USER_H
#define USER_H

#include <QxOrm.h>

/**
 * @class User
 * @brief 用户实体类
 * @details 映射到数据库中的 user 表，包含用户的基本信息
 */
class User
{
public:
    // 默认构造函数
    User() : m_id(0), m_age(0), m_isActive(true) {}

    // 完整构造函数
    User(long id, const QString& name, const QString& email, int age, bool isActive)
        : m_id(id), m_name(name), m_email(email), m_age(age), m_isActive(isActive) {}

    // Getter 和 Setter 方法
    long id() const { return m_id; }
    void setId(long id) { m_id = id; }

    QString name() const { return m_name; }
    void setName(const QString& name) { m_name = name; }

    QString email() const { return m_email; }
    void setEmail(const QString& email) { m_email = email; }

    int age() const { return m_age; }
    void setAge(int age) { m_age = age; }

    bool isActive() const { return m_isActive; }
    void setActive(bool active) { m_isActive = active; }

    QString createdAt() const { return m_createdAt; }
    void setCreatedAt(const QString& createdAt) { m_createdAt = createdAt; }

private:
    long m_id;              // 用户ID (主键)
    QString m_name;         // 用户名
    QString m_email;        // 邮箱地址
    int m_age;              // 年龄
    bool m_isActive;        // 是否激活
    QString m_createdAt;    // 创建时间
};

// =====================================================
// QxOrm 注册宏定义
// =====================================================

// 注册主键
QX_REGISTER_PRIMARY_KEY(User, long)

// 注册类成员到数据库字段映射
QX_REGISTER_HPP_QX_ORM(User, qx::register_class<User>())

#endif // USER_H
