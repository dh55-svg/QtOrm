/**
 * @file main.cpp
 * @brief 主程序入口
 * @details 演示QxOrm数据库查询操作的各种用法
 */

#include <QCoreApplication>
#include <QDebug>
#include <QDateTime>

#include "database/DatabaseManager.h"
#include "models/User.h"
#include "models/Product.h"
#include "models/Order.h"
#include "dao/UserDao.h"
#include "dao/ProductDao.h"
#include "dao/OrderDao.h"

// =====================================================
// 测试函数声明
// =====================================================

void testUserOperations();      // 测试用户操作
void testProductOperations();   // 测试产品操作
void testOrderOperations();     // 测试订单操作
void testComplexQueries();      // 测试复杂查询
void printSeparator();          // 打印分隔线

// =====================================================
// 主函数
// =====================================================

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    qDebug() << "========================================";
    qDebug() << "QxOrm 数据库查询项目演示";
    qDebug() << "========================================";

    // 初始化数据库
    if (!DatabaseManager::instance().initialize("qxorm_test.db")) {
        qDebug() << "数据库初始化失败:" << DatabaseManager::instance().lastError();
        return -1;
    }

    printSeparator();

    // 执行各项测试
    testUserOperations();
    testProductOperations();
    testOrderOperations();
    testComplexQueries();

    printSeparator();
    qDebug() << "所有测试完成!";

    // 关闭数据库
    DatabaseManager::instance().close();

    return 0;
}

// =====================================================
// 测试用户操作
// =====================================================

void testUserOperations()
{
    qDebug() << "\n【测试用户操作】";
    printSeparator();

    // 1. 插入用户
    qDebug() << "\n1. 插入用户数据:";
    User user1(0, "张三", "zhangsan@example.com", 25, true);
    User user2(0, "李四", "lisi@example.com", 30, true);
    User user3(0, "王五", "wangwu@example.com", 28, false);
    User user4(0, "赵六", "zhaoliu@example.com", 35, true);

    UserDao::insert(user1);
    UserDao::insert(user2);
    UserDao::insert(user3);
    UserDao::insert(user4);

    // 2. 查询单个用户
    qDebug() << "\n2. 根据ID查询用户:";
    User fetchedUser;
    if (UserDao::fetchById(1, fetchedUser)) {
        qDebug() << "  ID:" << fetchedUser.id()
                 << ", 姓名:" << fetchedUser.name()
                 << ", 邮箱:" << fetchedUser.email()
                 << ", 年龄:" << fetchedUser.age()
                 << ", 活跃:" << fetchedUser.isActive();
    }

    // 3. 查询所有用户
    qDebug() << "\n3. 查询所有用户:";
    QList<User> allUsers = UserDao::fetchAll();
    qDebug() << "  共" << allUsers.size() << "个用户";
    for (const User& u : allUsers) {
        qDebug() << "  -" << u.name() << "(" << u.email() << ")";
    }

    // 4. 模糊查询用户
    qDebug() << "\n4. 根据名称模糊查询(包含'张'):";
    QList<User> nameUsers = UserDao::fetchByName("张");
    for (const User& u : nameUsers) {
        qDebug() << "  -" << u.name();
    }

    // 5. 查询活跃用户
    qDebug() << "\n5. 查询活跃用户:";
    QList<User> activeUsers = UserDao::fetchActiveUsers();
    qDebug() << "  活跃用户数:" << activeUsers.size();

    // 6. 年龄范围查询
    qDebug() << "\n6. 查询年龄25-30岁的用户:";
    QList<User> ageUsers = UserDao::fetchByAgeRange(25, 30);
    for (const User& u : ageUsers) {
        qDebug() << "  -" << u.name() << ", 年龄:" << u.age();
    }

    // 7. 更新用户
    qDebug() << "\n7. 更新用户信息:";
    fetchedUser.setAge(26);
    fetchedUser.setEmail("zhangsan_new@example.com");
    UserDao::update(fetchedUser);
    qDebug() << "  用户ID 1的年龄更新为26";

    // 8. 统计
    qDebug() << "\n8. 用户统计:";
    qDebug() << "  总用户数:" << UserDao::count();
    qDebug() << "  活跃用户数:" << UserDao::countActive();
}

// =====================================================
// 测试产品操作
// =====================================================

void testProductOperations()
{
    qDebug() << "\n\n【测试产品操作】";
    printSeparator();

    // 1. 插入产品
    qDebug() << "\n1. 插入产品数据:";
    Product prod1(0, "笔记本电脑", "高性能商务笔记本", 5999.0, 50, 1);
    Product prod2(0, "智能手机", "最新款智能手机", 3999.0, 100, 2);
    Product prod3(0, "平板电脑", "轻薄平板电脑", 2999.0, 30, 1);
    Product prod4(0, "智能手表", "运动智能手表", 999.0, 5, 3);

    ProductDao::insert(prod1);
    ProductDao::insert(prod2);
    ProductDao::insert(prod3);
    ProductDao::insert(prod4);

    // 2. 查询所有产品
    qDebug() << "\n2. 查询所有产品:";
    QList<Product> allProducts = ProductDao::fetchAll();
    for (const Product& p : allProducts) {
        qDebug() << "  -" << p.name() << ", 价格:" << p.price() << ", 库存:" << p.stock();
    }

    // 3. 价格范围查询
    qDebug() << "\n3. 查询价格1000-5000的产品:";
    QList<Product> priceProducts = ProductDao::fetchByPriceRange(1000.0, 5000.0);
    for (const Product& p : priceProducts) {
        qDebug() << "  -" << p.name() << ", 价格:" << p.price();
    }

    // 4. 低库存查询
    qDebug() << "\n4. 查询库存不足10的产品:";
    QList<Product> lowStockProducts = ProductDao::fetchLowStock(10);
    for (const Product& p : lowStockProducts) {
        qDebug() << "  -" << p.name() << ", 库存:" << p.stock();
    }

    // 5. 按分类查询
    qDebug() << "\n5. 查询分类ID为1的产品:";
    QList<Product> categoryProducts = ProductDao::fetchByCategory(1);
    for (const Product& p : categoryProducts) {
        qDebug() << "  -" << p.name();
    }

    // 6. 统计
    qDebug() << "\n6. 产品统计:";
    qDebug() << "  总产品数:" << ProductDao::count();
}

// =====================================================
// 测试订单操作
// =====================================================

void testOrderOperations()
{
    qDebug() << "\n\n【测试订单操作】";
    printSeparator();

    // 1. 创建订单
    qDebug() << "\n1. 创建订单:";
    Order order1(0, 1, 1, 2, 11998.0, "pending");
    Order order2(0, 2, 2, 1, 3999.0, "completed");
    Order order3(0, 1, 3, 3, 8997.0, "pending");
    Order order4(0, 3, 1, 1, 5999.0, "shipped");

    OrderDao::insert(order1);
    OrderDao::insert(order2);
    OrderDao::insert(order3);
    OrderDao::insert(order4);

    // 2. 查询所有订单
    qDebug() << "\n2. 查询所有订单:";
    QList<Order> allOrders = OrderDao::fetchAll();
    for (const Order& o : allOrders) {
        qDebug() << "  - 订单ID:" << o.id()
                 << ", 用户ID:" << o.userId()
                 << ", 产品ID:" << o.productId()
                 << ", 数量:" << o.quantity()
                 << ", 总价:" << o.totalPrice()
                 << ", 状态:" << o.status();
    }

    // 3. 按用户查询订单
    qDebug() << "\n3. 查询用户ID为1的订单:";
    QList<Order> userOrders = OrderDao::fetchByUserId(1);
    qDebug() << "  共" << userOrders.size() << "个订单";

    // 4. 按状态查询订单
    qDebug() << "\n4. 查询待处理订单:";
    QList<Order> pendingOrders = OrderDao::fetchByStatus("pending");
    qDebug() << "  共" << pendingOrders.size() << "个待处理订单";

    // 5. 更新订单状态
    qDebug() << "\n5. 更新订单状态:";
    OrderDao::updateStatus(1, "completed");
    qDebug() << "  订单ID 1的状态已更新为completed";

    // 6. 统计
    qDebug() << "\n6. 订单统计:";
    qDebug() << "  总订单数:" << OrderDao::count();
    qDebug() << "  待处理订单数:" << OrderDao::countByStatus("pending");
    qDebug() << "  已完成订单数:" << OrderDao::countByStatus("completed");
}

// =====================================================
// 测试复杂查询
// =====================================================

void testComplexQueries()
{
    qDebug() << "\n\n【测试复杂查询】";
    printSeparator();

    // 1. 使用QxOrm查询构建器
    qDebug() << "\n1. 使用查询构建器进行复杂查询:";

    // 查询价格大于2000且库存大于20的产品
    qx_query query;
    query.where("price").isGreaterThan(2000.0)
         .and_("stock").isGreaterThan(20);

    QList<Product> complexProducts;
    QSqlError err = qx::dao::fetch_by_query(query, complexProducts);

    if (!err.isValid()) {
        qDebug() << "  价格>2000且库存>20的产品:";
        for (const Product& p : complexProducts) {
            qDebug() << "    -" << p.name() << ", 价格:" << p.price() << ", 库存:" << p.stock();
        }
    }

    // 2. 排序查询
    qDebug() << "\n2. 按价格降序查询产品:";
    qx_query sortQuery;
    sortQuery.orderAsc("price", false);  // false表示降序

    QList<Product> sortedProducts;
    qx::dao::fetch_by_query(sortQuery, sortedProducts);

    for (const Product& p : sortedProducts) {
        qDebug() << "  -" << p.name() << ", 价格:" << p.price();
    }

    // 3. 限制结果数量
    qDebug() << "\n3. 查询前3个用户:";
    qx_query limitQuery;
    limitQuery.limit(3);

    QList<User> limitedUsers;
    qx::dao::fetch_by_query(limitQuery, limitedUsers);

    for (const User& u : limitedUsers) {
        qDebug() << "  -" << u.name();
    }

    // 4. 组合条件查询
    qDebug() << "\n4. 查询活跃且年龄大于25的用户:";
    qx_query combinedQuery;
    combinedQuery.where("is_active").isEqualTo(1)
                 .and_("age").isGreaterThan(25);

    QList<User> combinedUsers;
    qx::dao::fetch_by_query(combinedQuery, combinedUsers);

    for (const User& u : combinedUsers) {
        qDebug() << "  -" << u.name() << ", 年龄:" << u.age();
    }
}

// =====================================================
// 辅助函数
// =====================================================

void printSeparator()
{
    qDebug() << "----------------------------------------";
}
