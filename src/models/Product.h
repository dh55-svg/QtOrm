/**
 * @file Product.h
 * @brief 产品数据模型类
 * @details 定义产品表的ORM映射，包含产品基本信息
 */

#ifndef PRODUCT_H
#define PRODUCT_H

#include <QxOrm.h>

/**
 * @class Product
 * @brief 产品实体类
 * @details 映射到数据库中的 product 表，包含产品的基本信息
 */
class Product
{
public:
    // 默认构造函数
    Product() : m_id(0), m_price(0.0), m_stock(0), m_categoryId(0) {}

    // 完整构造函数
    Product(long id, const QString& name, const QString& description,
            double price, int stock, long categoryId)
        : m_id(id), m_name(name), m_description(description),
          m_price(price), m_stock(stock), m_categoryId(categoryId) {}

    // Getter 和 Setter 方法
    long id() const { return m_id; }
    void setId(long id) { m_id = id; }

    QString name() const { return m_name; }
    void setName(const QString& name) { m_name = name; }

    QString description() const { return m_description; }
    void setDescription(const QString& description) { m_description = description; }

    double price() const { return m_price; }
    void setPrice(double price) { m_price = price; }

    int stock() const { return m_stock; }
    void setStock(int stock) { m_stock = stock; }

    long categoryId() const { return m_categoryId; }
    void setCategoryId(long categoryId) { m_categoryId = categoryId; }

private:
    long m_id;              // 产品ID (主键)
    QString m_name;         // 产品名称
    QString m_description;  // 产品描述
    double m_price;         // 价格
    int m_stock;            // 库存数量
    long m_categoryId;      // 分类ID
};

// =====================================================
// QxOrm 注册宏定义
// =====================================================

QX_REGISTER_PRIMARY_KEY(Product, long)
QX_REGISTER_HPP_QX_ORM(Product, qx::register_class<Product>())

#endif // PRODUCT_H
