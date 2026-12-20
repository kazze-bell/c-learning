/* remind.c —— 一个按日期排序的提醒表
 *
 * 核心思想：
 *   每输入一条，就把它插到"正确的位置"，让整张表始终有序。
 *   全程没有"排序"这个动作，有序性是插入时顺手维持的。
 */

#include <stdio.h>
#include <string.h>

#define MAX_REMIND 50      /* 最多存 50 条 */
#define MSG_LEN 60         /* 每条内容最多 60 个字符 */

int read_line(char str[], int n);   /* 自己写的"读一整行"，比 gets 安全 */

int main(void)
{
    /* reminders 是 50 个字符串，每个字符串 63 字节：
     *   2 字节放日期（" 5" 这种等宽格式）
     *  60 字节放内容
     *   1 字节放结尾的 '\0'
     * 合起来 = 2 + 60 + 1 = 63 = MSG_LEN + 3
     */
    char reminders[MAX_REMIND][MSG_LEN + 3];

    char day_str[3];           /* 日期转成的字符串："%2d" 最多 2 位 + '\0' */
    char msg_str[MSG_LEN + 1]; /* 内容：最多 60 位 + '\0' */

    int day;                   /* 用户输入的日期（数字） */
    int i, j;                  /* i = 插入位置；j = 挪动用的游标 */
    int num_remind = 0;        /* 已存几条，也是"下一个空位"的下标 */

    for (;;) {                 /* 无限循环，靠内部的 break 退出 */

        /* ① 满了就收工，不然会写越界 */
        if (num_remind == MAX_REMIND) {
            printf("-- No space left --\n");
            break;
        }

        printf("Enter day and reminder: ");

        /* ② 读日期，%2d = 最多读 2 位数字。
         *    注意：读完数字就停，这一行剩下的内容还留在缓冲区里。
         */
        scanf("%2d", &day);

        /* ③ 输入 0 表示结束 */
        if (day == 0)
            break;

        /* ④ 把数字日期转成【等宽的字符串】，例如 5 → " 5"。
         *    为什么要转？
         *      1. 后面 strcat 只能拼接字符串，不能拼数字
         *      2. "%2d" 让所有日期都是 2 个字符，"10" 和 " 5" 比大小时
         *         字典序才和数值序一致（如果用 "%d"，"5" 会比 "10" 大，就错了）
         */
        sprintf(day_str, "%2d", day);

        /* ⑤ 读这一行的剩余部分作为内容。
         *    日期和内容必须敲在同一行，例如：5 Buy milk
         *    scanf 吃掉了 "5"，read_line 从 " Buy milk" 开始读，
         *    所以 msg_str 开头会带一个空格 —— 这就是输出里日期和内容
         *    之间那个空隙的来源。
         */
        read_line(msg_str, MSG_LEN);

        /* ⑥ 找插入位置：从前往后扫，找到【第一条日期比新日期大】的记录，
         *    就停在那儿 —— 新的应该插在它前面。
         *    如果新日期比所有都大，循环自然走完，此时 i == num_remind，
         *    正好表示"追加到末尾"。
         */
        for (i = 0; i < num_remind; i++)
            if (strcmp(day_str, reminders[i]) < 0)
                break;

        /* ⑦ 把从 i 开始的所有记录整体后移一格，腾出 reminders[i]。
         *    必须【倒着挪】（j--），因为正着挪会把还没搬走的数据覆盖掉。
         *    如果 i == num_remind（追加的情况），这个循环一次都不执行。
         */
        for (j = num_remind; j > i; j--)
            strcpy(reminders[j], reminders[j - 1]);

        /* ⑧ 先写日期，再把内容接在后面。
         *    strcpy 会覆盖，所以日期必须先写；strcat 是追加，接在后面。
         */
        strcpy(reminders[i], day_str);
        strcat(reminders[i], msg_str);

        /* ⑨ 条数加一，下一个空位往后挪 */
        num_remind++;
    }

    /* ⑩ 按顺序打印。只打印前 num_remind 条，
     *    后面没用的空位一个字都不碰。
     */
    printf("\nDay Reminder\n");
    for (i = 0; i < num_remind; i++)
        printf(" %s\n", reminders[i]);

    return 0;
}

/* read_line —— 读一整行到 str 里，最多存 n 个字符
 *
 * 和 gets 的区别：多了长度限制，不会越界。
 * 和 scanf("%s") 的区别：不跳过空白，读到换行才停（空格也读进来）。
 */
int read_line(char str[], int n)
{
    int ch;          /* 必须是 int！因为 getchar 返回 int，要能装 EOF(-1) */
    int i = 0;       /* 已经存了几个字符 */

    /* 每次循环三步：读一个字符 → 判断是不是换行 → 不是就存进去 */
    while ((ch = getchar()) != '\n') {

        /* 空间够才存。注意这个 if 在循环里、赋值外面：
         * 超长的字符照样被读掉（从缓冲区清走），只是不存进数组。
         * 这样多余的输入不会留给下一次 read_line。
         */
        if (i < n)
            str[i++] = ch;      /* 先存 str[i]，再让 i 加 1 */
    }

    str[i] = '\0';   /* 补上字符串的终止符 —— 自己写的输入函数必须手动补 */
    return i;        /* 返回实际存了几个字符（可能小于输入的长度） */
}