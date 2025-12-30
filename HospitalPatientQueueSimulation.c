#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define MAXQSIZE 100
#define MAXSIZE 100
#define BSIZE 3
#define DA 3
#define DB 20
#define DC 2
#define error 0
#define OK 1

typedef char QElemType[BSIZE + 1];

// 队列的结构体
typedef struct
{
    QElemType *base;
    int front;
    int rear;
    int length;
} SqQueue;

SqQueue *InitQueue(int len);
int EnQueue(SqQueue *Q, QElemType e);
int DeQueue(SqQueue *Q, QElemType *e);
int QueueTraverse(SqQueue *Q);
int randbase(SqQueue *Q);
QElemType *read();
int appointment(SqQueue *A, SqQueue *B, SqQueue *C);
int menu();
int ClearQueue(SqQueue *Q);

int main()
{
    menu();
    return 0;
}

int ClearQueue(SqQueue *Q) {
    if (Q == NULL) {
        return error; 
    }
    Q->front = 0;    
    Q->rear = 0;     
    return OK;       
}

int appointment(SqQueue *A, SqQueue *B, SqQueue *C)
{

    printf("请问您想要预约哪位医生的号:\n"
           "若想预约吴医生请输入：A；\n"
           "若想预约蔡医生请输入：B\n"
           "若想预约林医生请输入：C\n");
    char f;
    scanf(" %c", &f);

    if (f == 'A')
    {
        if (A->rear == DA)
        {
            printf("此医生已满号，请您选择另一位医生，或者改日再约，给您造成不便，十分抱歉，祝您免受病痛折磨，早日康复！\n");

        }
        else
        {
            printf("此医生未满号,请输入您的三位数病历号，将为您预约医生。\n");
            QElemType *str = read();
            int k;
            if (*str != NULL)
            {
                k = EnQueue(A, *str);
            }
            if (k)
                printf("已预约成功，请您到休息区排队等候，注意大厅的叫号信息\n");
            else
                printf("预约失败");
        }
    }
    else if (f == 'B')
    {
        if (B->rear == DB)
        {
            printf("此医生已满号，请您选择另一位医生，或者改日再约，给您造成不便，十分抱歉，祝您免受病痛折磨，早日康复！\n");
        }
        printf("此医生未满号,请输入您的三位数病历号，将为您预约医生。\n");
        QElemType *str = read();
        int k;
        if (*str != NULL)
        {
            k = EnQueue(B, *str);
        }
        if (k)
            printf("已预约成功，请您到休息区排队等候，注意大厅的叫号信息\n");
        else
            printf("预约失败");
    }
    else
    {
        if (C->rear == DC)
        {
            printf("此医生已满号，请您选择另一位医生，或者改日再约，给您造成不便，十分抱歉，祝您免受病痛折磨，早日康复！\n");
        }
        printf("此医生未满号,请输入您的三位数病历号，将为您预约医生。\n");
        QElemType *str = read();
        int k;
        if (*str != NULL)
        {
            k = EnQueue(C, *str);
        }
        if (k)
            printf("已预约成功，请您到休息区排队等候，注意大厅的叫号信息\n");
        else
            printf("预约失败");
    }

    return 0;
}

QElemType *read()
{
    QElemType *f = (QElemType *)malloc(sizeof(QElemType));
    if (!f)
        return NULL;

    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    for (int i = 0; i < BSIZE; i++)
    {
        char ch = getchar();

        if (ch == EOF)
        {
            printf("输入被中断！\n");
            free(f);
            return NULL;
        }

        if (ch < '0' || ch > '9')
        {
            printf("病历号必须是数字！\n");
            free(f);
            return NULL;
        }
        (*f)[i] = ch;
    }
    (*f)[BSIZE] = '\0';
    return f;
}

int menu()
{
    SqQueue *A, *B, *C;
    A = InitQueue(DA);
    B = InitQueue(DB);
    C = InitQueue(DC);

    randbase(A);
    randbase(B);
    randbase(C);

    printf("欢迎登录预约系统，我是小助手鱼鱼，很高兴为您服务！\n请选择您需要的服务：\n1.预约（排队）\n2.就诊\n3.查看预约情况（查看排队）\n4.预约停止，医生就诊\n5.下班\n");

    // 输入服务
    char a;
    scanf(" %c", &a);
    QElemType e;

    // 进行服务
    do
    {
        switch (a)
        {
        case '1':
            appointment(A, B, C);
            break;
        case '2':
            printf("请选择医生(A/B/C): ");
            char doc;
            scanf(" %c", &doc);
            if (doc == 'A')
                DeQueue(A, &e);
            else if (doc == 'B')
                DeQueue(B, &e);
            else if (doc == 'C')
                DeQueue(C, &e);
            for (int i = 0; i < BSIZE; i++)
            {
                printf("%c", e[i]);
            }
            break;
        case '3':
            printf("吴医生队列:\n");
            QueueTraverse(A);
            printf("蔡医生队列:\n");
            QueueTraverse(B);
            printf("林医生队列:\n");
            QueueTraverse(C);
            break;
        case '4':
            printf("预约停止，当前排队情况:\n");
            printf("吴医生队列:\n");
            QueueTraverse(A);
            ClearQueue(A);
            printf("蔡医生队列:\n");
            QueueTraverse(B);
            ClearQueue(B);
            printf("林医生队列:\n");
            QueueTraverse(C);
            ClearQueue(C);
            break;
        case '5':
            printf("系统已关闭，谢谢使用！\n");
            return 0;
        default:
            printf("无效选项，请重新输入！\n");
        }
        printf("请输入操作选项: ");
        scanf(" %c", &a);

    } while (1);

    return 0;
}

// 随机生成病号历，并入队，将医生的号排剩一个，方便操作
int randbase(SqQueue *Q)
{
    QElemType str;
    // 将队列排剩一个
    for (int j = 0; j < Q->length - 1; j++)
    {

        for (int i = 0; i < BSIZE; i++)
        {
            int num = rand() % 10;
            str[i] = '0' + num;
        }
        str[BSIZE] = '\0';
        EnQueue(Q, str);
    }
    return 1;
}
// 入队
int EnQueue(SqQueue *Q, QElemType e)
{
    if ((Q->rear + 1) % MAXQSIZE == Q->front)
        return error;

    strcpy(Q->base[Q->rear], e);
    Q->rear = (Q->rear + 1) % MAXQSIZE;
    return OK;
}

// 构造队列
SqQueue *InitQueue(int len)
{
    SqQueue *q = (SqQueue *)malloc(sizeof(SqQueue));
    if (!q)
        exit(error);
    q->base = (QElemType *)malloc(MAXQSIZE * sizeof(QElemType));
    if (!q->base)
        exit(error);
    q->front = 0;
    q->rear = 0;
    q->length = len;
    return q;
}
// 2.就诊/出队
int DeQueue(SqQueue *Q, QElemType *e)
{
    if ((Q->rear + 1) % MAXQSIZE == Q->front)
        return error;
    for (int i = 0; i < BSIZE; i++)
    {
        (*e)[i] = Q->base[Q->front][i];
    }
    Q->front = (Q->front + 1) % MAXQSIZE;
    return OK;
}

// 3.查看排队
// 遍历打印队列
int QueueTraverse(SqQueue *q)
{
    if (q->front == q->rear)
    {
        printf("无人预约\n");
        return OK;
    }
    int temp = q->front;
    while (temp != q->rear)
    {
        for (int i = 0; i < BSIZE; i++)
        {
            printf("%c", q->base[temp][i]);
        }
        printf("\n");
        temp = (temp + 1) % MAXQSIZE;
    }
    return 0;
}