# 链表：从写不出来到 L2 通过
这周我把单链表的六个函数写完了：create / insert_head / insert_tail /
delete_node / print_list / destroy，加了 main 测试，ASan 无报错。

过程并不顺：带着骨架写的时候一次全对，合上书重写第一遍只对了 3/6。
insert_head 的方向写反了（写成了 head->next = new），insert_tail 的
while 条件错了四次（写了 p != NULL 而不是 p->next != NULL），
delete_node 的 prev 没跟着前进。

想清楚的几件事：头插是 new->next = head，然后 new 成为新头；删除需要
prev 是因为单链表只能往后走；尾插的循环停在 p->next == NULL（最后一个
节点）；头插和删除都要接返回值，因为 head 可能变 —— 不接就是堆内存泄漏。


头插要写 new->next = head，而不是 head->next = new —— 因为是new的next指向头，然后new成为新的头链，
而不是尾插那样在尾部插入，返回头部需要head = insert_head(head, 实参);左侧的head承接，避免内存泄露

删除需要 prev：因为cur往下走到需要删除的位置的时候，需要将指向下一个链的位置
交给处于上一个位置的prev的next，这时候prev的next指向cur指向的next，才衔接的上

尾插的循环用 while (p->next != NULL) 而不是 p != NULL：
当p = NULL的时候，已经没有类似于value和next的东西了，无值也没办法把next指向新链，
而且p->next == NULL的时候正好没有指向，可以把next指向新链

头插和删除都要接返回值，因为 head 可能变。（不接返回值，新节点没人指向
→ 堆内存泄漏。）
头链变了的情况下没有承接的话，相对于堆（内存）泄露；
而删除可能出现删除头链的情况，需要返回头链


【ps：这些问题都是ds登记我的错误类型，再进行审查有没有概念上的模糊，错误】
