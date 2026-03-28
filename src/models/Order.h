/**
 * @file Order.h
 * @brief 订单数据模型类
 * @details 定义订单表的ORM映射，包含订单基本信息
 */

#ifndef ORDER_H
#define ORDER_H

#include <QxOrm.h>

/**
 * @class Order
 * @brief 订单实体类
 * @details 映射到数据库中的 order 表，包含订单的基本信息
 */
class Order
{
public:
    // 默认构造函数
    Order() : m_id(0), m_userId(0), m_productId(0), m_quantity(0), m_totalPrice(0.0) {}

    // 完整构造函数
    Order(long id, long userId, long productId, int quantity, double totalPrice, const QString& status)
        : m_id(id), m_userId(userId), m_productId(productId),
          m_quantity(quantity), m_totalPrice(totalPrice), m_status(status) {}

    // Getter 和 Setter 方法
    long id() const { return m_id; }
    void setId(long id) { m_id = id; }

    long userId() const { return m_userId; }
    void setUserId(long userId) { m_userId = userId; }

    long productId() const { return m_productId; }
    void setProductId(long productId) { m_productId = productId; }

    int quantity() const { return m_quantity; }
    void setQuantity(int quantity) { m_quantity = quantity; }

    double totalPrice() const { return m_totalPrice; }
    void setTotalPrice(double totalPrice) { m_totalPrice = totalPrice; }

    QString status() const { return m_status; }
    void setStatus(const QString& status) { m_status = status; }

    QString orderDate() const { return m_orderDate; }
    void setOrderDate(const QString& orderDate) { m_orderDate = orderDate; }

private:
    long m_id;              // 订单ID (主键)
    long m_userId;          // 用户ID (外键)
    long m_productId;       // 产品ID (外键)
    int m_quantity;         // 购买数量
    double m_totalPrice;    // 总价
    QString m_status;       // 订单状态
    QString m_orderDate;    // 订单日期
};

// =====================================================
// QxOrm 注册宏定义
// =====================================================

QX_REGISTER_PRIMARY_KEY(Order, long)
QX_REGISTER_HPP_QX_ORM(Order, qx::register_class<Order>())

#endif // ORDER_H
