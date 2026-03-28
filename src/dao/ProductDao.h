/**
 * @file ProductDao.h
 * @brief 产品数据访问对象
 * @details 提供产品表的CRUD操作和查询功能
 */

#ifndef PRODUCTDAO_H
#define PRODUCTDAO_H

#include "../models/Product.h"
#include <QList>
#include <QxOrm.h>

/**
 * @class ProductDao
 * @brief 产品数据访问类
 * @details 封装产品表的所有数据库操作
 */
class ProductDao
{
public:
    /**
     * @brief 插入新产品
     * @param product 产品对象
     * @return 成功返回true，失败返回false
     */
    static bool insert(Product& product);

    /**
     * @brief 更新产品信息
     * @param product 产品对象
     * @return 成功返回true，失败返回false
     */
    static bool update(const Product& product);

    /**
     * @brief 保存产品（插入或更新）
     * @param product 产品对象
     * @return 成功返回true，失败返回false
     */
    static bool save(Product& product);

    /**
     * @brief 根据ID删除产品
     * @param id 产品ID
     * @return 成功返回true，失败返回false
     */
    static bool remove(long id);

    /**
     * @brief 根据ID查询产品
     * @param id 产品ID
     * @param product 输出产品对象
     * @return 成功返回true，失败返回false
     */
    static bool fetchById(long id, Product& product);

    /**
     * @brief 查询所有产品
     * @return 产品列表
     */
    static QList<Product> fetchAll();

    /**
     * @brief 根据名称模糊查询产品
     * @param name 产品名称（支持模糊匹配）
     * @return 产品列表
     */
    static QList<Product> fetchByName(const QString& name);

    /**
     * @brief 根据价格范围查询产品
     * @param minPrice 最低价格
     * @param maxPrice 最高价格
     * @return 产品列表
     */
    static QList<Product> fetchByPriceRange(double minPrice, double maxPrice);

    /**
     * @brief 查询库存不足的产品
     * @param threshold 库存阈值
     * @return 产品列表
     */
    static QList<Product> fetchLowStock(int threshold);

    /**
     * @brief 根据分类查询产品
     * @param categoryId 分类ID
     * @return 产品列表
     */
    static QList<Product> fetchByCategory(long categoryId);

    /**
     * @brief 统计产品总数
     * @return 产品数量
     */
    static long count();
};

#endif // PRODUCTDAO_H
