/**
 * @file User.cpp
 * @brief 用户数据模型实现
 * @details 定义用户类的QxOrm注册映射
 */

#include "User.h"

// =====================================================
// QxOrm 注册实现
// =====================================================

QX_REGISTER_CPP_QX_ORM(User)

namespace qx {

/**
 * @brief 注册User类到QxOrm
 * @param t User类的模板实例
 * @details 定义数据库表名、字段映射和关系
 */
template <>
void register_class(User& t)
{
    // 设置数据库表名
    t.setName("user");

    // 注册数据成员（字段映射）
    t.id(&User::m_id, "id");                        // 主键
    t.data(&User::m_name, "name", 1);               // 用户名
    t.data(&User::m_email, "email", 2);             // 邮箱
    t.data(&User::m_age, "age", 3);                 // 年龄
    t.data(&User::m_isActive, "is_active", 4);      // 是否激活
    t.data(&User::m_createdAt, "created_at", 5);    // 创建时间
}

} // namespace qx
