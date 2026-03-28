/**
 * @file OrderDao.h
 * @brief 订单数据访问对象
 * @details 提供订单表的CRUD操作和查询功能
 */

#ifndef ORDERDAO_H
#define ORDERDAO_H

#include "../models/Order.h"
#include <QList>
#include <QxOrm.h>

/**
 * @class OrderDao
 * @brief 订单数据访问类
 * @details 封装订单表的所有数据库操作
 */
class OrderDao
{
public:
    /**
     * @brief 插入新订单
     * @param order 订单对象
     * @return 成功返回true，失败返回false
     */
    static bool insert(Order& order);

    /**
     * @brief 更新订单信息
     * @param order 订单对象
     * @return 成功返回true，失败返回false
     */
    static bool update(const Order& order);

    /**
     * @brief 保存订单（插入或更新）
     * @param order 订单对象
     * @return 成功返回true，失败返回false
     */
    static bool save(Order& order);

    /**
     * @brief 根据ID删除订单
     * @param id 订单ID
     * @return 成功返回true，失败返回false
     */
    static bool remove(long id);

    /**
     * @brief 根据ID查询订单
     * @param id 订单ID
     * @param order 输出订单对象
     * @return 成功返回true，失败返回false
     */
    static bool fetchById(long id, Order& order);

    /**
     * @brief 查询所有订单
     * @return 订单列表
     */
    static QList<Order> fetchAll();

    /**
     * @brief 根据用户ID查询订单
     * @param userId 用户ID
     * @return 订单列表
     */
    static QList<Order> fetchByUserId(long userId);

    /**
     * @brief 根据产品ID查询订单
     * @param productId 产品ID
     * @return 订单列表
     */
    static QList<Order> fetchByProductId(long productId);

    /**
     * @brief 根据状态查询订单
     * @param status 订单状态
     * @return 订单列表
     */
    static QList<Order> fetchByStatus(const QString& status);

    /**
     * @brief 更新订单状态
     * @param id 订单ID
     * @param status 新状态
     * @return 成功返回true，失败返回false
     */
    static bool updateStatus(long id, const QString& status);

    /**
     * @brief 统计订单总数
     * @return 订单数量
     */
    static long count();

    /**
     * @brief 统计指定状态的订单数量
     * @param status 订单状态
     * @return 订单数量
     */
    static long countByStatus(const QString& status);
};

#endif // ORDERDAO_H
