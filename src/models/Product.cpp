/**
 * @file Product.cpp
 * @brief 产品数据模型实现
 * @details 定义产品类的QxOrm注册映射
 */

#include "Product.h"

// =====================================================
// QxOrm 注册实现
// =====================================================

QX_REGISTER_CPP_QX_ORM(Product)

namespace qx {

/**
 * @brief 注册Product类到QxOrm
 * @param t Product类的模板实例
 * @details 定义数据库表名、字段映射
 */
template <>
void register_class(Product& t)
{
    // 设置数据库表名
    t.setName("product");

    // 注册数据成员（字段映射）
    t.id(&Product::m_id, "id");                        // 主键
    t.data(&Product::m_name, "name", 1);               // 产品名称
    t.data(&Product::m_description, "description", 2); // 产品描述
    t.data(&Product::m_price, "price", 3);             // 价格
    t.data(&Product::m_stock, "stock", 4);             // 库存
    t.data(&Product::m_categoryId, "category_id", 5);  // 分类ID
}

} // namespace qx
