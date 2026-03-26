//stu.h
#pragma once
#include<iostream>
#include<cstdio>
#include<cctype>
#include<cstring>
#include<cstdlib>
#include<conio.h>
using namespace std;

struct UserData {
	char username[20]="";
	char password[20]="";
};

struct Student {
	long id = 0;		//学号
	char name[50]="";	//姓名
	char sex[10]="";	//性别
	double score[3] = { 0 };//成绩
	double total=0;	//总分
	int rank=0;		//名次
};
//交换函数
template<typename T>
inline void Swap(T* a, T* b) {
	T temp = *a;
	*a = *b;
	*b = temp;
}
enum{LOW,HIGH,ENGLISH,SEX,NAME,ID,SEC,DESEC};

/*
	功能：从文件读取所有学生数据到数组
	返回值：void
*/
void readAllStudents(Student stu[],int& len);

/*
	功能：统计每门学科最高分、最低分、以及平均分
	返回值：bool
*/
bool StatisticStudents(Student stu[], int len);

/*
	功能：将所有学生数据写入文件
	返回值void
*/
void writeAllStudents(Student stu[],int len);

/*
	功能：展示菜单面板，提供增删改查的选项
	返回值：void
*/
void showMenu();

/*
	功能：输入学生信息后进行增加操作
	返回值：bool
*/
bool AddStudent(Student stu[],int& len);

/*
	功能：按学号对学生信息进行删除操作
	返回值：bool
*/
bool DeleteStudent(Student stu[],int& len);

/*
	功能：按照学号对学生信息进行修改操作
	返回值：bool
*/
bool ChangeStudent(Student stu[],int len);

/*
	功能：按照学号查询学生信息
	返回值：bool
*/
bool LookUpStudent(const Student stu[],int len);

/*
	功能：学生成绩的排序，按总成绩,使用冒泡排序
	返回值：bool
*/
bool SortStudent(Student stu[],int choice);

/*
	功能：单科排序
	返回值：void
*/
void SortStudent(Student stu[], int way, int choice);

/*
	功能：显示所有的学生信息
	返回值：void
*/
bool ShowInfroStu(Student stu[],int len);

/*
	功能：计算最低分或者最高分
		如果choice为1，计算最高分 choice为0，计算最低分
		val为返回的最值 row为选择需要计算的科目
	返回值：double
*/
double Calbest_val(Student stu[],double& val,int row,int choice);

/*
	功能：计算每列分数总和并求平均分
	返回值：double
*/
double CalAver(Student stu[], double& val, int row);

/*
	功能：查询学生是否在数组中
	返回值：int
*/
int isInStudent(const Student stu[], int len);

/*
	功能：用于计算排名，需要考虑同分的情况
	返回值:bool
*/
bool CalRank(Student stu[],int choice);

/*
	功能：单科排名
	返回值：void
*/
void CalRank(Student stu[], int way, int choice);

/*
	功能：模糊查找学生,根据姓名
	返回值：void
*/
void fuzzySearch(const Student stu[]);

/*
	功能：对各个成绩进行排序
		0.对语文排序 1.对数学排序 2.对英语排序 其他：无效选项
	返回值：void
*/
void SortOtherScore(Student stu[],int len);

/*
	功能：用于处理不符合规范的数据
	返回值:void
*/
void HandleData(double& score);
void HandleData(long& score);
void HandleData(char*str,int len,int choice);

/*
	功能：统计各科的分数段位
		（<60)记录为挂科不及格 （60~80）记录为良好 (80~100)记录为优秀
	返回值:void
*/
void StaPointSegment(Student stu[]);

/*
	功能：制作登录系统,输入用户账号密码可以进入
	如果登录成功->就进入到菜单界面
	如果登录失败->就重新登录或者选择注册
	登录失败提示{
		1.账号对密码错 2.账号错密码错
		所以需要有一个账号检测函数，检测账号是否正确或者错误
		如果是1情况 考虑提示用户密码错误
		如果是2情况 考虑提示用户账号错误或者是没有注册该账号
	}
	返回值：void
*/
void Login();

/*
	功能：注册系统，记录用户账号密码
	账号密码规范规则
		1.账号不能为空
	还需要注意人数问题 三个就算满
	返回值：void
*/
void Logon();

/*
	功能：欢迎系统
	用于给用户提供选项
	返回值：void
*/
void Welcome();

/*
	功能：用于检测用户密码强度
	返回值：bool
*/
bool CheckIntensity(const char*);

/*
	功能：用于检测用户账号是否重复
	返回值：bool
*/
bool CheckID(const char*);

/*
	功能：隐藏用户密码
	返回值：void
*/
void HidePwd();

/*
	功能：基本信息管理
		  提供增删改查功能
	返回值：void
*/
void InfroManager();

/*
	功能：考试成绩管理系统
	返回值：void
*/
void ScoreManager();
