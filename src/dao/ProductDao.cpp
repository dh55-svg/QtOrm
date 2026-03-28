/**
 * @file ProductDao.cpp
 * @brief 产品数据访问对象实现
 * @details 实现产品表的所有数据库操作
 */

#include "ProductDao.h"
#include "../database/DatabaseManager.h"
#include <QDebug>

// =====================================================
// CRUD 基础操作
// =====================================================

bool ProductDao::insert(Product& product)
{
    QSqlError err = qx::dao::insert(product);
    if (err.isValid()) {
        qDebug() << "插入产品失败:" << err.text();
        return false;
    }
    qDebug() << "插入产品成功, ID:" << product.id();
    return true;
}

bool ProductDao::update(const Product& product)
{
    QSqlError err = qx::dao::update(product);
    if (err.isValid()) {
        qDebug() << "更新产品失败:" << err.text();
        return false;
    }
    qDebug() << "更新产品成功, ID:" << product.id();
    return true;
}

bool ProductDao::save(Product& product)
{
    QSqlError err = qx::dao::save(product);
    if (err.isValid()) {
        qDebug() << "保存产品失败:" << err.text();
        return false;
    }
    qDebug() << "保存产品成功, ID:" << product.id();
    return true;
}

bool ProductDao::remove(long id)
{
    Product product;
    product.setId(id);
    QSqlError err = qx::dao::delete_by_id(product);
    if (err.isValid()) {
        qDebug() << "删除产品失败:" << err.text();
        return false;
    }
    qDebug() << "删除产品成功, ID:" << id;
    return true;
}

bool ProductDao::fetchById(long id, Product& product)
{
    product.setId(id);
    QSqlError err = qx::dao::fetch_by_id(product);
    if (err.isValid()) {
        qDebug() << "查询产品失败:" << err.text();
        return false;
    }
    return true;
}

// =====================================================
// 查询操作
// =====================================================

QList<Product> ProductDao::fetchAll()
{
    QList<Product> productList;
    QSqlError err = qx::dao::fetch_all(productList);
    if (err.isValid()) {
        qDebug() << "查询所有产品失败:" << err.text();
    }
    return productList;
}

QList<Product> ProductDao::fetchByName(const QString& name)
{
    QList<Product> productList;

    qx_query query;
    query.where("name").like(QString("%%1%").arg(name));

    QSqlError err = qx::dao::fetch_by_query(query, productList);
    if (err.isValid()) {
        qDebug() << "根据名称查询产品失败:" << err.text();
    }
    return productList;
}

QList<Product> ProductDao::fetchByPriceRange(double minPrice, double maxPrice)
{
    QList<Product> productList;

    qx_query query;
    query.where("price").isGreaterThanOrEqualTo(minPrice)
         .and_("price").isLessThanOrEqualTo(maxPrice);

    QSqlError err = qx::dao::fetch_by_query(query, productList);
    if (err.isValid()) {
        qDebug() << "根据价格范围查询产品失败:" << err.text();
    }
    return productList;
}

QList<Product> ProductDao::fetchLowStock(int threshold)
{
    QList<Product> productList;

    qx_query query;
    query.where("stock").isLessThan(threshold);

    QSqlError err = qx::dao::fetch_by_query(query, productList);
    if (err.isValid()) {
        qDebug() << "查询低库存产品失败:" << err.text();
    }
    return productList;
}

QList<Product> ProductDao::fetchByCategory(long categoryId)
{
    QList<Product> productList;

    qx_query query;
    query.where("category_id").isEqualTo(categoryId);

    QSqlError err = qx::dao::fetch_by_query(query, productList);
    if (err.isValid()) {
        qDebug() << "根据分类查询产品失败:" << err.text();
    }
    return productList;
}

// =====================================================
// 统计操作
// =====================================================

long ProductDao::count()
{
    return qx::dao::count<Product>();
}
