/**
 * @file Order.cpp
 * @brief 订单数据模型实现
 * @details 定义订单类的QxOrm注册映射
 */

#include "Order.h"

// =====================================================
// QxOrm 注册实现
// =====================================================

QX_REGISTER_CPP_QX_ORM(Order)

namespace qx {

/**
 * @brief 注册Order类到QxOrm
 * @param t Order类的模板实例
 * @details 定义数据库表名、字段映射
 */
template <>
void register_class(Order& t)
{
    // 设置数据库表名
    t.setName("order");

    // 注册数据成员（字段映射）
    t.id(&Order::m_id, "id");                        // 主键
    t.data(&Order::m_userId, "user_id", 1);          // 用户ID
    t.data(&Order::m_productId, "product_id", 2);    // 产品ID
    t.data(&Order::m_quantity, "quantity", 3);       // 数量
    t.data(&Order::m_totalPrice, "total_price", 4);  // 总价
    t.data(&Order::m_status, "status", 5);           // 状态
    t.data(&Order::m_orderDate, "order_date", 6);    // 订单日期
}

} // namespace qx
