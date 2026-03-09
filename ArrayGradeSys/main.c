#include <stdio.h>
#include <stdbool.h>
#include <string.h>

//学生人数最多
#define MAX_STU 100


int students[MAX_STU][2];//学生数组
int count;//系统已存学生实际人数


//自定义打印菜单函数
void menu(void) {
	printf("----------------------------------\n");
	printf("|  1、 学生成绩录入              |\n");
	printf("|  2、 学生成绩修改              |\n");
	printf("|  3、 学生成绩删除              |\n");
	printf("|  4、 学生成绩查询              |\n");
	printf("|  5、 学生成绩打印              |\n");
	printf("|  6、 学生成绩保存              |\n");
	printf("|  7、 学生成绩读取              |\n");
	printf("|  8、 学生成绩排序（冒泡排序）  |\n");
	printf("|  9、 学生成绩排序（插入排序）  |\n");
	printf("|  10、学生成绩排序（选择排序）      |\n");
	printf("|  0、 退        出              |\n");
	printf("----------------------------------\n");
	printf("请输入您的选择（0-10）: \n");

}

//录入学生成绩
void add_score(void) {
//	1.判断人数是否已满
	if (count >= MAX_STU) {
		puts("人数已满！");
		return;
	}

//	2.人数未满，执行录入
	while (count < MAX_STU) {
		printf("学号：");
		scanf("%d", &students[count][0]);
		printf("成绩：");
		scanf("%d", &students[count][1]);
		printf("录入成功！（%d/%d）\n", ++count, MAX_STU);

		if (count == MAX_STU) break;

		printf("继续录入？（y/n）：");

		char flag;
		scanf(" %c", &flag);   // 空格自动吃掉回车

		while(flag != 'y' && flag != 'Y' && flag != 'n' && flag != 'N') {
			printf("输入有误，请重新输入y/n\n");
			scanf(" %c", &flag);
		}

		if (flag == 'n' || flag == 'N') {
			break;
		}
	}
}

//打印学生成绩
void print_score(void) {

	if(count == 0 ) {
		printf("暂无学生信息！\n");
		return;
	}

	//	打印
	printf("学号\t-\t成绩\n");
	int i;
	for( i= 0; i < count; i++) {
		printf("%d\t-\t%d\n",students[i][0],students[i][1]);
	}
	printf("共打印%d条学生数据！\n",i);

}

//查询学生成绩
void search_score(void) {

	if(count == 0) {
		printf("暂无学生信息！\n");
		return;
	}
	//	1.提醒用户输入学生学号
	printf("请输入要查询的学生学号：\n");

	//	2.接收用户输入的学号
	int id = 0;
	scanf("%d",&id);

	//	3.将输入的学号和数组中的学号依次比较
	for(int i=0; i<count; i++) {
		if(students[i][0] == id) {
			printf("学号为%d\t成绩：%d\n",id,students[i][1]);
			return;
		}
	}

//	4.不存在
	printf("学号%d不存在！\n",id);

}

//修改学生成绩
void update_score(void) {
	if (count == 0) {
		puts("暂无学生信息！");
		return;
	}

	int id;
	printf("请输入要修改成绩的学生学号：");
	scanf("%d", &id);

	for (int i = 0; i < count; ++i)
		if (students[i][0] == id) {
			printf("当前成绩：%d\n", students[i][1]);
			printf("请输入新成绩：");
			scanf("%d", &students[i][1]);
			puts("修改成功！");
			return;
		}

	printf("学号 %d 不存在！\n", id);
}

//删除学生成绩
void delete_score(void) {
//	1.判断有无学生
	if (count == 0) {
		puts("暂无学生信息！");
		return;
	}
//2.获取要删除的学生学号
	printf("请输入要删除的学生学号：");
	int id;
	scanf("%d", &id);

//	3.删除学生
	for (int i = 0; i< count; i++){
		if(students[i][0] == id){
			for(int j = i; j< count -1; j++){
				students[j][0]= students[j+1][0];
				students[j][1]= students[j+1][1];
			}
			count --;
			printf("成功删除学号为%d的学生成绩！\n",id);
			return;
		}
	}
	printf("未找到学号为%d的学生成绩！\n",id);

}

//保存学生成绩
void save_score(void) {

	if(count == 0) {
		printf("暂无学生信息可保存！\n");
		return;
	}

	//文件尾部再写一遍当前内存里的全部数据
	//末尾追加+读写
	FILE *fp = fopen("d:\\score_test.txt","a+");

	if(fp == NULL) {
		printf("文件打开失败！\n");
		system("pause");//按任意键继续
		return;
	} else {
		int i = 0;
		while(i<count) { //没读取完所有数据
			fprintf(fp,"%d,%d\n",students[i][0],students[i][1]);//读写格式要保持一致
			i++;
		}
		fclose(fp);	//闭文件，刷新缓冲区
		printf("保存%d条学生信息成功！\n",i);

	}
}

//读取学生成绩
void read_score(void) {

	FILE *fp = fopen("d:\\score_test.txt","r");

	if(fp == NULL) {
		printf("文件打开失败！\n");
		system("pause");
		return;
	} else {
		int i = 0;
		//!= EOF 一个都没读到（文件结束、空行、格式不对），返回 EOF（通常是 -1）
		//== 2 文件还未结束，且必须一次读取2个数据：学号，成绩，自动舍弃不合格的数据
		while(fscanf(fp,"%d,%d\n",&students[count][0],&students[count][1]) == 2) {
			i++;
			count++;
		}

		fclose(fp);

		if(i == 0) {
			printf("文件为空或格式错误，暂无数据可读取！\n");
		} else {
			printf("成功读取%d条数据！系统（%d/%d）\n",i,count,MAX_STU);
		}
	}
}


// 冒泡排序：成绩升序，同时学号随成绩一起交换
void score_sort_by_bubble(void) {
	if (count < 2) {                 // 0 或 1 条数据没必要排
		puts("数据量不足，无需排序！");
		return;
	}

	puts("正在进行冒泡排序（从小到大）...");

	/* 外层：控制轮数 */
	for (int i = 0; i < count - 1; ++i) {

		bool swapped = false;        /* 优化：本轮是否发生过交换 */

		/* 内层：两两比较 */
		for (int j = 0; j < count - 1 - i; ++j) {
			if (students[j][1] > students[j + 1][1]) {   // 成绩大的往后沉

				/* 同时交换学号和成绩 */
				int tmpId    = students[j][0];
				int tmpScore = students[j][1];

				students[j][0] = students[j + 1][0];
				students[j][1] = students[j + 1][1];

				students[j + 1][0] = tmpId;
				students[j + 1][1] = tmpScore;

				swapped = true;
			}
		}

		if (!swapped) {              /* 已经有序，提前结束 */
			break;
		}
	}

	puts("排序成功！");
}


int main(int argc, char *argv[]) {
	int choice = -1;

	printf("**学生成绩管理系统**\n");
	while (choice != 0) {
		menu();                     // 1. 打印菜单
		scanf("%d", &choice);       // 2. 读取用户选择

		switch (choice) {
			case 1:
				add_score();
				break;
			case 2:
				update_score();
				break;
			case 3:
				delete_score();
				break;
			case 4:
				search_score();
				break;
			case 5:
				print_score();
				break;
			case 6:
				save_score();
				break;
			case 7:
				read_score();
				break;
			case 8:
				score_sort_by_bubble();
				break;
			case 0:
				printf("谢谢使用！再见！\n");
				break;
			default:
				printf("输入错误，请重新输入！\n");
				break;
		}
	} // 3. 只要不是 0 就继续循环

	return 0;
}