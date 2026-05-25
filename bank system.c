#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

typedef struct {
    char accountId[20];
    char userName[20];
    char password[20];
} User;

typedef struct {
    User user;
    double balance;
} Account;

void deposit(Account* acc, double money);
void withdraw(Account* acc, double money);
void queryBalance(Account* acc);

void runTest() {
    printf("========== 村镇银行系统单元测试开始 ==========\n");
    Account testAcc;
    strcpy(testAcc.user.accountId, "20260001");
    strcpy(testAcc.user.userName, "测试用户");
    strcpy(testAcc.user.password, "123456");
    testAcc.balance = 1000;

    printf("\n【测试1：正常存款】\n");
    deposit(&testAcc, 500);

    printf("\n【测试2：正常取款】\n");
    withdraw(&testAcc, 300);

    printf("\n【测试3：负数金额异常测试】\n");
    deposit(&testAcc, -200);
    withdraw(&testAcc, -100);

    testAcc.balance = 200;
    printf("\n【测试4：余额不足取款测试】\n");
    withdraw(&testAcc, 500);

    printf("\n========== 所有测试执行完毕 ==========\n");
}

void deposit(Account* acc, double money) {
    if (money <= 0) {
        printf("存款失败！金额必须大于0！\n");
        return;
    }
    acc->balance += money;
    printf("存款成功！本次存入：%.2f 元\n", money);
    printf("当前余额：%.2f 元\n", acc->balance);
}

void withdraw(Account* acc, double money) {
    if (money <= 0) {
        printf("取款失败！金额必须大于0！\n");
        return;
    }
    if (money > acc->balance) {
        printf("取款失败！账户余额不足！\n");
        return;
    }
    acc->balance -= money;
    printf("取款成功！本次取出：%.2f 元\n", money);
    printf("当前余额：%.2f 元\n", acc->balance);
}

void queryBalance(Account* acc) {
    printf("当前账户余额：%.2f 元\n", acc->balance);
}

int main() {
    int choice;
    double money;
    char newPwd[20];

    Account acc;
    strcpy(acc.user.accountId, "20260001");
    strcpy(acc.user.userName, "张三");
    strcpy(acc.user.password, "123456");
    acc.balance = 0.0;

    while (1) {
        printf("\n===== 村镇银行储蓄业务系统 =====\n");
        printf("1. 查询账户余额\n");
        printf("2. 存款业务\n");
        printf("3. 取款业务\n");
        printf("4. 修改账户密码\n");
        printf("5. 运行单元测试\n");
        printf("6. 退出系统\n");
        printf("请输入操作序号：");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            queryBalance(&acc);
            break;
        case 2:
            printf("请输入存款金额：");
            scanf("%lf", &money);
            deposit(&acc, money);
            break;
        case 3:
            printf("请输入取款金额：");
            scanf("%lf", &money);
            withdraw(&acc, money);
            break;
        case 4:
            printf("请输入新密码：");
            scanf("%19s", newPwd);
            newPwd[19] = '\0';
            strcpy(acc.user.password, newPwd);
            printf("密码修改成功！\n");
            break;
        case 5:
            runTest();
            break;
        case 6:
            printf("系统退出成功，感谢使用！\n");
            return 0;
        default:
            printf("输入错误，请选择正确序号！\n");
        }
    }
    return 0;
}