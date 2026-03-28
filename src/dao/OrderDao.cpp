/**
 * @file OrderDao.cpp
 * @brief 订单数据访问对象实现
 * @details 实现订单表的所有数据库操作
 */

#include "OrderDao.h"
#include "../database/DatabaseManager.h"
#include <QDebug>

// =====================================================
// CRUD 基础操作
// =====================================================

bool OrderDao::insert(Order& order)
{
    QSqlError err = qx::dao::insert(order);
    if (err.isValid()) {
        qDebug() << "插入订单失败:" << err.text();
        return false;
    }
    qDebug() << "插入订单成功, ID:" << order.id();
    return true;
}

bool OrderDao::update(const Order& order)
{
    QSqlError err = qx::dao::update(order);
    if (err.isValid()) {
        qDebug() << "更新订单失败:" << err.text();
        return false;
    }
    qDebug() << "更新订单成功, ID:" << order.id();
    return true;
}

bool OrderDao::save(Order& order)
{
    QSqlError err = qx::dao::save(order);
    if (err.isValid()) {
        qDebug() << "保存订单失败:" << err.text();
        return false;
    }
    qDebug() << "保存订单成功, ID:" << order.id();
    return true;
}

bool OrderDao::remove(long id)
{
    Order order;
    order.setId(id);
    QSqlError err = qx::dao::delete_by_id(order);
    if (err.isValid()) {
        qDebug() << "删除订单失败:" << err.text();
        return false;
    }
    qDebug() << "删除订单成功, ID:" << id;
    return true;
}

bool OrderDao::fetchById(long id, Order& order)
{
    order.setId(id);
    QSqlError err = qx::dao::fetch_by_id(order);
    if (err.isValid()) {
        qDebug() << "查询订单失败:" << err.text();
        return false;
    }
    return true;
}

// =====================================================
// 查询操作
// =====================================================

QList<Order> OrderDao::fetchAll()
{
    QList<Order> orderList;
    QSqlError err = qx::dao::fetch_all(orderList);
    if (err.isValid()) {
        qDebug() << "查询所有订单失败:" << err.text();
    }
    return orderList;
}

QList<Order> OrderDao::fetchByUserId(long userId)
{
    QList<Order> orderList;

    qx_query query;
    query.where("user_id").isEqualTo(userId);

    QSqlError err = qx::dao::fetch_by_query(query, orderList);
    if (err.isValid()) {
        qDebug() << "根据用户ID查询订单失败:" << err.text();
    }
    return orderList;
}

QList<Order> OrderDao::fetchByProductId(long productId)
{
    QList<Order> orderList;

    qx_query query;
    query.where("product_id").isEqualTo(productId);

    QSqlError err = qx::dao::fetch_by_query(query, orderList);
    if (err.isValid()) {
        qDebug() << "根据产品ID查询订单失败:" << err.text();
    }
    return orderList;
}

QList<Order> OrderDao::fetchByStatus(const QString& status)
{
    QList<Order> orderList;

    qx_query query;
    query.where("status").isEqualTo(status);

    QSqlError err = qx::dao::fetch_by_query(query, orderList);
    if (err.isValid()) {
        qDebug() << "根据状态查询订单失败:" << err.text();
    }
    return orderList;
}

bool OrderDao::updateStatus(long id, const QString& status)
{
    Order order;
    if (!fetchById(id, order)) {
        return false;
    }
    order.setStatus(status);
    return update(order);
}

// =====================================================
// 统计操作
// =====================================================

long OrderDao::count()
{
    return qx::dao::count<Order>();
}

long OrderDao::countByStatus(const QString& status)
{
    qx_query query;
    query.where("status").isEqualTo(status);
    return qx::dao::count<Order>(query);
}
