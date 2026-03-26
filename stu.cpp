#include"stu.h"
const int MaxSize = 50;
Student stu[MaxSize+1];
int len = 0;	//记录现在的长度
//记录最高分、最低分、平均分
double Highest[4];
double Lowest[4];
double Average[4];
const char* filename = "Student.txt";	//学生

const char* fname = "user.txt";	//用户
UserData current_user;//当前的用户
UserData read_user;//读取的用户

//将读取所有的学生数据到数组中
void readAllStudents(Student stu[],int& len) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		len=0;
		cout << "文件为空\n";
		return;
	}
	len = 0;
	Student temp;
	while (fscanf(file, "%ld %s %s %lf %lf %lf %lf %d", &temp.id, temp.name, temp.sex, &temp.score[0],
		&temp.score[1], &temp.score[2], &temp.total, &temp.rank) != EOF) {
		stu[++len] = temp;
	}
	fclose(file);
}
//将写入所有的学生数据（覆盖原数据）
void writeAllStudents(Student stu[],int len) {
	FILE* file = fopen(filename, "w");
	if (file == NULL) {
		cout << "无法创建文件！\n";
		return;
	}
	for (int i = 1; i < len + 1; i++)
		fprintf(file, "%ld %49s %9s %.1lf %.1lf %.1lf %.1lf %d\n", stu[i].id, stu[i].name, stu[i].sex, stu[i].score[0],
			stu[i].score[1], stu[i].score[2], stu[i].total, stu[i].rank);
	fclose(file);
}

void showMenu() {
	readAllStudents(stu, len);//开始的时候先加载文件
	char choice;
	do {
		cout << "--------学生管理系统--------\n";
		cout << "1.学生基本信息管理系统\n"
			<<"2.学生成绩管理系统\n"
			<< "q.退出\n";

		cout << "--------学生管理系统--------\n";
		cout << "请输入："; cin >> choice;
		switch (choice) {
		case '1':system("cls"); InfroManager(); break;
		case '2':system("cls"); ScoreManager(); break;
		case'Q':
		case 'q':system("cls"); Welcome(); break;
		default:cout << "无效选项\n"; system("pause"); system("cls"); break;
		}
	} while (choice != 'q' && choice!='Q');
}

bool AddStudent(Student stu[],int& len) {
	if (len >= MaxSize) { cout << "人数已经满了\n"; return false; }
	Student temp;
	cout << "请输入学生信息\n";
	cout << "学生学号："; cin>>temp.id;
	HandleData(temp.id);
	for (int i = 1; i <= len; i++) {
		if (temp.id == stu[i].id) { cout << "已经有该名学生\n"; return false; }
	}
	cin.get();
	cout << "学生姓名："; cin.get(temp.name,50).get();
	HandleData(temp.name,strlen(temp.name), NAME);
	cout << "学生性别："; cin.get(temp.sex,10).get();
	HandleData(temp.sex,strlen(temp.sex), SEX);
	//成绩范围应该要在0~100以内
	cout << "学生语文成绩："; cin >> temp.score[0];
	HandleData(temp.score[0]);
	cout << "学生数学成绩："; cin >> temp.score[1];
	HandleData(temp.score[1]);
	cout << "学生英语成绩："; cin >> temp.score[2];
	HandleData(temp.score[2]);
	for (int i = 0; i < 3; i++)
		temp.total += temp.score[i];
	int choice;
	cout << "当前学生信息：\n";
	cout << "学号:" << temp.id << " 姓名:" << temp.name << " 性别:" << temp.sex
		<< " 语文成绩:" << temp.score[0] << " 数学成绩:" << temp.score[1]
		<< " 英语成绩:" << temp.score[2] << " 总分:" << temp.total << endl;
	cout << "确认添加吗？\n1.确认\t2.取消\n";
	cin >> choice;
	if (choice == 1) {
		stu[++len] = temp;	//第len+1个学生
		//添加后立即保存到文件写入
		writeAllStudents(stu, len);
		cout << "添加成功！\n";
	}
	else if (choice == 2) {
		cout << "取消成功！\n";
		return true;
	}
	else {
		cout << "无效选项！\n";
		return false;
	}
	
	return true;
}

//根据学号查找学生位序
int isInStudent(const Student stu[], int len) {
	long id; int n = 0;
	cout << "请输入学生学号："; cin >> id;
	HandleData(id);
	for (int i = 1; i < len+1; i++) {
		if (id == stu[i].id) { n = i; return n; }
	}
	if (!n) { cout << "无该学号学生！\n"; return 0; }
	
}

bool DeleteStudent(Student stu[], int& len) {
	int d = isInStudent(stu, len);
	if (!d) return false;
	Student original = stu[d];
	int choice;
	cout << "当前学生信息：\n";
	cout << "学号:" << stu[d].id << " 姓名:" << stu[d].name << " 性别:" << stu[d].sex
		<< " 语文成绩:" << stu[d].score[0] << " 数学成绩:" << stu[d].score[1]
		<< " 英语成绩:" << stu[d].score[2] << " 总分:" << stu[d].total << endl;
	cout << "确认删除吗？\n1.确认\t2.取消\n";
	cout << "请输入:"; cin >> choice;
	if (choice == 1) {
		for (int i = d + 1; i < len + 1; i++)
			stu[i - 1] = stu[i];//前移数组
		len--;
		//删除后更新文件
		writeAllStudents(stu, len);
		cout << "删除成功！\n";
		return true;
	}
	else if (choice == 2) {
		cout << "取消成功！\n";
		return true;
	}
	else { cout << "无效选项！\n"; return false; }
}

bool ChangeStudent(Student stu[], int len) {
	int c = isInStudent(stu, len);
	if (!c) return false;

	// 保存原始数据，用于取消操作时恢复
	Student original = stu[c];
	int choice;
	bool modified = false; // 标记是否有修改

	cout << "当前学生信息：\n";
	cout << "学号:" << stu[c].id << " 姓名:" << stu[c].name << " 性别:" << stu[c].sex
		<< " 语文成绩:" << stu[c].score[0] << " 数学成绩:" << stu[c].score[1]
		<< " 英语成绩:" << stu[c].score[2] << " 总分:" << stu[c].total << endl;

	cout << "\n1.学号 2.姓名 3.性别 4.语文成绩 5.数学成绩 6.英语成绩 7.保存修改 8.取消修改\n"
		<< "请选择要修改的内容:";

	while (cin >> choice) {
		if (choice == 7) { // 保存修改
			if (modified) {
				writeAllStudents(stu, len);
				cout << "修改已保存\n";
			}
			else {
				cout << "未做任何修改\n";
			}
			return true;
		}
		else if (choice == 8) { // 取消修改
			stu[c] = original;
			cout << "已取消修改\n";
			return true;
		}

		switch (choice) {
		case 1: {
			long newId;
			cout << "请输入新学号:";
			cin>>newId;
			// 验证学号唯一性
			bool exists = false;
			for (int i = 1; i <= len; i++) {
				if (i != c && newId == stu[i].id) {
					exists = true;
					break;
				}
			}
			if (exists) {
				cout << "学号已存在，请重新输入\n";
				break;
			}
			HandleData(newId);
			stu[c].id = newId;
			modified = true;
			cout << "学号修改成功\n";
			break;
		}
		case 2: {
			char newName[50];
			cout << "请输入新姓名:";
			cin>>newName;
			// 验证姓名长度
			if (strlen(newName) >= 50) {
				cout << "姓名过长，请输入少于50个字符的姓名\n";
				break;
			}
			HandleData(newName, 50, NAME);
			strcpy(stu[c].name, newName);
			modified = true;
			cout << "姓名修改成功\n";
			break;
		}
		case 3: {
			char newSex[10];
			cout << "请输入新性别(男/女):";
			cin >> newSex;
			// 简单验证性别格式
			HandleData(newSex, strlen(newSex), SEX);
			strcpy(stu[c].sex, newSex);
			modified = true;
			cout << "性别修改成功\n";
			break;
		}
		case 4:
		case 5:
		case 6: {
			int scoreIndex = choice - 4;
			double newScore;
			cout << "请输入新" << (scoreIndex == 0 ? "语文" : (scoreIndex == 1 ? "数学" : "英语")) << "成绩:";
			cin >> newScore;
			// 验证成绩范围
			if (newScore < 0 || newScore > 100) {
				cout << "成绩无效，请输入0-100之间的分数\n";
				break;
			}
			stu[c].score[scoreIndex] = newScore;
			// 重新计算总分
			stu[c].total = stu[c].score[0] + stu[c].score[1] + stu[c].score[2];
			modified = true;
			cout << (scoreIndex == 0 ? "语文" : (scoreIndex == 1 ? "数学" : "英语")) << "成绩修改成功\n";
			break;
		}
		default:
			cout << "无效选择，请重新输入(1-8)\n";
			break;
		}
		cout << "请选择下一项操作:";
	}
	return false;
}

bool LookUpStudent(const Student stu[], int len) {
	cout << "请选择查询方式\n1.精确查询\n2.模糊查询\n3.退出\n";
	int choice;
	cin >> choice;
	if (choice == 1) {
		int l = isInStudent(stu, len);
		if (!l) return false;
		cout << "该名学生信息为：\n";
		cout << "学号：" << stu[l].id << " 姓名：" << stu[l].name << " 性别：" << stu[l].sex
			<< " 语文成绩：" << stu[l].score[0] << " 数学成绩：" << stu[l].score[1] << " 英语成绩："
			<< stu[l].score[2] << " 总分：" << stu[l].total << " 名次：" << stu[l].rank << endl;
	}
	else if (choice == 2) {
		fuzzySearch(stu);
	}
	else if (choice == 3) {
		cout << "已退出\n";
		return true;
	}
	else {
		if (!(cin >> choice)) {
			cin.clear();
			while (cin.get() != '\n')
				continue;
		}
			
		cout << "无效选项\n终止查询\n";
		return false;
	}
	while (true) {
		system("pause");
		system("cls");
		cout << "是否继续查询？\n";
		cout << "1.继续\n2.取消\n";
		cout << "输入："; cin >> choice;
		if (choice == 2) break;
		else if (choice != 1) {
			cout << "无效选项\n终止查询\n"; return false;
		}
		cout << "请选择查询方式\n1.精确查询\n2.模糊查询\n3.退出\n";
		cin >> choice;
		if (choice == 1) {
			int l = isInStudent(stu, len);
			if (!l) return false;
			cout << "该名学生信息为：\n";
			cout << "学号：" << stu[l].id << " 姓名：" << stu[l].name << " 性别：" << stu[l].sex
				<< " 语文成绩：" << stu[l].score[0] << " 数学成绩：" << stu[l].score[1] << " 英语成绩："
				<< stu[l].score[2] << " 总分：" << stu[l].total << " 名次：" << stu[l].rank << endl;
		}
		else if (choice == 2) {
			fuzzySearch(stu);
		}
		else if (choice == 3) {
			cout << "已退出\n";
			return true;
		}
		else {
			cout << "无效选项\n终止查询\n";
			return false;
		}
	}
	return true;
}

bool ShowInfroStu(Student stu[], int len) {
	if (len == 0) {
		cout << "学生信息表为空\n"; return false;
	}
	char choice;
	cout << "排序方式\n";
	cout << "1.升序\n2.降序\n3.取消展示\n";
	cout << "请选择排序方式："; cin >> choice;
	if (choice == '1')
		CalRank(stu,SEC);
	else if (choice == '2')
		CalRank(stu,DESEC);
	else if (choice == '3')
	{
		cout << "已取消\n";
		return true;
	}
	else {
		cout << "无效选项\n";
		return false;
	}
	cout << "学号\t姓名\t性别\t语文成绩\t数学成绩\t英语成绩\t总分\t排名\n";
	for (int i = 1; i <= len; ++i) {
		Student s = stu[i];
		cout << s.id << '\t' << s.name << '\t' << s.sex << '\t'
			<< s.score[0] << "\t\t" << s.score[1] << "\t\t" << s.score[2] << "\t\t"
			<< s.total << "\t" << s.rank << '\n';
	}
	writeAllStudents(stu, len);

	return true;
}

bool SortStudent(Student stu[],int choice) {
	if (len == 0 || len>MaxSize) return false;
	//降序
	if (choice == DESEC) {
		for (int i = 1; i < len; ++i) {
			for (int j = i + 1; j <= len; ++j) {
				if (stu[j].total > stu[i].total)
					Swap(&stu[j], &stu[i]);
			}
		}
	}
	//升序
	else if (choice == SEC) {
		for (int i = 1; i < len; ++i) {  // 外层循环从1开始，控制轮次
			int cnt = 0;
			for (int j = 1; j <= len - i; j++) {  // 内层循环到 len - i 结束
				if (stu[j].total > stu[j + 1].total) {
					Swap(&stu[j], &stu[j + 1]);
					cnt++;
				}
			}
			if (cnt == 0) break;  // 无交换则提前结束
		}
	}
	return true;
}

void SortStudent(Student stu[], int way, int choice) {
	//降序
	if (way == DESEC) {
		for (int i = 1; i < len; ++i) {
			for (int j = i + 1; j <= len; ++j) {
				if (stu[j].score[choice] > stu[i].score[choice])
					Swap(&stu[j], &stu[i]);
			}
		}
	}
	//升序
	else if (way == SEC) {
		for (int i = 1; i < len; ++i) {  // 外层循环从1开始，控制轮次
			int cnt = 0;
			for (int j = 1; j <= len - i; j++) {  // 内层循环到 len - i 结束
				if (stu[j].score[choice] > stu[j + 1].score[choice]) {
					Swap(&stu[j], &stu[j + 1]);
					cnt++;
				}
			}
			if (cnt == 0) break;  // 无交换则提前结束
		}
	}
}

bool CalRank(Student stu[],int choice) {
	if (len == 0) return false;
	if (choice == DESEC) {
		SortStudent(stu,DESEC);
		stu[1].rank = 1;//第一名
		for (int i = 2; i <= len; ++i) {
			if (stu[i].total == stu[i - 1].total)
				stu[i].rank = stu[i - 1].rank;
			else stu[i].rank = i;
		}
	}
	else if (choice == SEC){
		SortStudent(stu,SEC);
		stu[len].rank = 1;  // 最高分（最后一个元素）排名1
		for (int i = len - 1; i >= 1; --i) {
			if (stu[i].total == stu[i + 1].total) {
				stu[i].rank = stu[i + 1].rank;  // 同分同排名
			}
			else {
				stu[i].rank = len - i + 1;  // 不同分按位置排名
			}
		}
	}
	
	return true;
}

void CalRank(Student stu[], int way, int choice) {
	if (len == 0) return;
	if (way == DESEC) {
		SortStudent(stu, way, choice);
		stu[1].rank = 1;//第一名
		for (int i = 2; i <= len; ++i) {
			if (stu[i].score[choice] == stu[i - 1].score[choice])
				stu[i].rank = stu[i - 1].rank;
			else stu[i].rank = i;
		}
	}
	else if (way == SEC) {
		SortStudent(stu, way, choice);
		stu[len].rank = 1;  // 最高分（最后一个元素）排名1
		for (int i = len - 1; i >= 1; --i) {
			if (stu[i].score[choice] == stu[i + 1].score[choice]) {
				stu[i].rank = stu[i + 1].rank;  // 同分同排名
			}
			else {
				stu[i].rank = len - i + 1;  // 不同分按位置排名
			}
		}
	}
}

bool StatisticStudents(Student stu[], int len) {
	if (len == 0) { cout << "人数为空\n"; return false; }
	//计算每一科的最高分和最低分
	for (int i = 0; i < 3; i++) {
		Calbest_val(stu, Highest[i], i, HIGH);
		Calbest_val(stu, Lowest[i], i, LOW);
		CalAver(stu, Average[i], i);
	}
	//计算总分平均分
	for (int i = 1; i <= len; i++) {
		Average[3] += stu[i].total;
	}
	Average[3] /= len;
	//找出总分的最高分和最低分
	if(!stu[1].rank) CalRank(stu, len,DESEC);	//如果还没有计算排名
	Highest[3] = stu[len].total > stu[1].total ? stu[len].total : stu[1].total;
	Lowest[3] = stu[1].total>stu[len].total?stu[len].total:stu[1].total;
	cout << fixed;
	cout.precision(2);
	cout.setf(ios_base::showpoint);
	cout << "\t最低分\t最高分\t平均分\n";
	cout << "语文\t" << Lowest[0] << '\t'<<Highest[0]<<'\t'<<Average[0]<<endl;
	cout << "数学\t" << Lowest[1] << '\t' << Highest[1] << '\t' << Average[1]<<endl;
	cout << "英语\t" << Lowest[2] << '\t' << Highest[2] << '\t' << Average[2]<<endl;
	cout << "总分\t" << Lowest[3] << '\t' << Highest[3] << '\t' << Average[3] << endl;
	return true;
}

double Calbest_val(Student stu[], double& val,int row, int choice) {
	//计算最高分
	if (choice==HIGH) {
		val = stu[1].score[row];
		for (int i = 1; i <= len; i++) {
			if (val < stu[i].score[row]) val = stu[i].score[row];
		}
		return val;
	}
	//最低分
	else if(!choice){
		val = stu[1].score[row];
		for (int i = 1; i <= len; i++) {
			if (val > stu[i].score[row]) val = stu[i].score[row];
		}
		return val;
	}
	else { cout << "无此选项\n"; return 0; }
}

double CalAver(Student stu[], double& val, int row) {
	double sum = 0.0;
	for (int i = 1; i <= len; i++) {
		sum += stu[i].score[row];
	}
	val = sum / len;
	return val;
}

void fuzzySearch(const Student stu[]) {
	int c = 0;
	cout << "请选择查询类别\n";
	cout << "1.姓名\n2.名次\n";
	cin >> c;
	int found = 0;
	if (c == 1) {
		char key[50] = "";
		cout << "请输入关键字（姓名）:";
		cin >> key;
		for (int i = 1; i <= len; i++)
			if (strstr(stu[i].name, key))
			{
				cout << "学号\t姓名\t性别\t语文成绩\t数学成绩\t英语成绩\t总分\t排名\n";
				Student s = stu[i];
				cout << s.id << '\t' << s.name << '\t' << s.sex << '\t'
					<< s.score[0] << "\t\t" << s.score[1] << "\t\t" << s.score[2] << "\t\t"
					<< s.total << '\t' << s.rank << '\n';
				found++;
			}
		if (!found) {
			cout << "未找到匹配同学！\n";
		}
	}
	else if (c == 2) {
		int rnk = 0;
		cout << "请输入名次：";
		cin >> rnk;
		for (int i = 1; i <= len; i++) {
			if (rnk == stu[i].rank) {
				cout << "学号\t姓名\t性别\t语文成绩\t数学成绩\t英语成绩\t总分\t排名\n";
				Student s = stu[i];
				cout << s.id << '\t' << s.name << '\t' << s.sex << '\t'
					<< s.score[0] << "\t\t" << s.score[1] << "\t\t" << s.score[2] << "\t\t"
					<< s.total << '\t' << s.rank << '\n';
				found++;
			}
		}
		if (!found) {
			cout << "未找到匹配同学！\n";
		}
	}
	
}

void SortOtherScore(Student stu[],int len) {
	if (len == 0) { cout << "学生人数为空！\n"; return; }
	cout << "请输入目标排序成绩\n0.语文成绩\n1.数学成绩\n2.英语成绩\n";
	int choice;
	if (!(cin >> choice)) {
		cin.clear();
		while (cin.get() != '\n')
			continue;
		cout << "无效选项，终止查询\n";
		return;
	}
	if (choice != 1 && choice != 2 && choice != 0)
	{
		cout << "无效输入\n";
		return;
	}
	int way;
	cout << "请选择排序方式\n1.升序\n2.降序\n";
	if (!(cin >> way)) {
		cin.clear();
		while (cin.get() != '\n')
			continue;
		cout << "无效选项，终止查询\n";
		return;
	}
	if (way == 1)
		CalRank(stu, SEC, choice);
	else if (way == 2)
		CalRank(stu, DESEC, choice);
	else { cout << "无效选项\n"; return; }
	cout << "姓名\t";
	switch (choice) {
	case 0:cout << "语文成绩\t"; break;
	case 1:cout << "数学成绩\t"; break;
	case 2:cout << "英语成绩\t"; break;
	}
	cout << "排名\n";
	
	for (int i = 1; i <= len; i++)
		cout << stu[i].name << '\t' << stu[i].score[choice]<<"\t\t"<<stu[i].rank<<endl;
}

void StaPointSegment(Student stu[]) {
	//创建一个记录分数段的二维数组,行为学科，列为分数段
	//0:chinese 1:math 2:english
	if (len == 0) { cout << "表为空\n"; return; }
	double PointSeg[3][4],cnt_fail,cnt_good,cnt_ex; 
	for (int j = 0; j < 3; j++) {
		cnt_fail = 0; cnt_good = 0; cnt_ex = 0;
		for (int i = 1; i <= len; i++) {
			if (stu[i].score[j] < 60) cnt_fail++;
			else if (stu[i].score[j] >= 60 && stu[i].score[j] <= 80) cnt_good++;
			else cnt_ex++;
		}
		PointSeg[j][0] = cnt_fail;
		PointSeg[j][1] = cnt_good;
		PointSeg[j][2] = cnt_ex;
		PointSeg[j][3] = cnt_fail / len;
	}
	cout << fixed;
	cout.precision(2);
	cout.setf(ios_base::showpoint);
	cout << "\t挂科(<60)\t良好(60~80)\t优秀(80~100)\t挂科率\n";
	cout << "语文\t" << PointSeg[0][0] << "\t\t" << PointSeg[0][1] << "\t\t" << PointSeg[0][2] << "\t\t" << PointSeg[0][3] * 100 << '%' << endl;
	cout << "数学\t" << PointSeg[1][0] << "\t\t" << PointSeg[1][1] << "\t\t" << PointSeg[0][2] << "\t\t" << PointSeg[1][3] * 100 << '%' << endl;
	cout << "英语\t" << PointSeg[2][0] << "\t\t" << PointSeg[2][1] << "\t\t" << PointSeg[0][2] << "\t\t" << PointSeg[2][3] * 100 << '%' << endl;

}

void HandleData(double& score) {
	while (true) {
		// 检查输入是否为有效数字
		if (cin.fail()) {
			cin.clear(); // 清除错误状态
			// 忽略缓冲区中剩余的无效输入
			while (cin.get() != '\n')
				continue;
			cout << "输入无效，请输入数字: ";
			cin >> score;
		}
		// 检查成绩范围
		else if (score < 0 || score > 100) {
			cout << "成绩必须在0-100之间，请重新输入: ";
			cin >> score;
		}
		else {
			break; // 输入有效，退出循环
		}
	}
}
void HandleData(long& id) {
	while (true) {
		// 检查输入是否为有效数字
		if (cin.fail()) {
			cin.clear(); // 清除错误状态
			// 忽略缓冲区中剩余的无效输入
			while (cin.get() != '\n')
				continue;
			cout << "输入无效，请输入数字: ";
			cin >> id;
		}
		// 检查学号范围
		else if (id<100 || id>999) {
			cout << "学号必须在100~999之间，请重新输入: ";
			cin >> id;
		}
		else {
			break; // 输入有效，退出循环
		}
	}
}
void HandleData(char* str, int len, int choice) {
	if (choice == SEX) {
		// 性别只能是"男"或"女"
		while (true) {
			if (strcmp(str, "男") == 0 || strcmp(str, "女") == 0) {
				break;
			}
			else {
				cout << "性别只能是(男)或(女)，请重新输入: ";
				cin >> str;
			}
		}
	}
	else if (choice == NAME) {
		// 姓名不能包含空白字符且不为空
		while (true) {
			bool hasSpace = false;
			for (int i = 0; i < strlen(str); ++i) {
				if (str[i]=='\t'||str[i]==' '||str[i]=='\n') { // 检查空白字符（空格、制表符等）
					hasSpace = true;
					break;
				}
			}
			if (strlen(str) == 0 || hasSpace) {
				cout << "姓名不能为空且不能包含空格，请重新输入: ";
				cin.get(); // 清除缓冲区换行符
				cin.get(str, len).get(); // 重新读取姓名
			}
			else {
				break;
			}
		}
	}
}

void Welcome() {
	int choice;
		cout << "========欢迎进入==========\n";
		cout << "=======学生管理系统=======\n";
		cout << "1.注册\n2.登录\n3.退出\n";
		cout << "请输入：";
		if (!(cin >> choice)) {
			cin.clear();
			while (cin.get() != '\n')
				continue;
			cout << "选项异常，已退出程序！\n";
			exit(0);
		}
		switch (choice) {
		case 1: Logon(); break;
		case 2: Login(); break;
		case 3: cout << "退出成功!\n"; return; break;
		default: cout << "无效选项"; system("pause"); system("cls"); break;
		}
}

void Logon() {
	cout << "++++++++欢迎进入++++++++\n";
	cout << "++++++用户注册系统++++++\n";

	while (true) {
		cout << "请输入用户名：";
		cin >> current_user.username;
		bool Repeat = CheckID(current_user.username);
		while (Repeat) {
			cout << "用户名重复了,请更换一个用户名！\n";
			cin >> current_user.username;
			Repeat = CheckID(current_user.username);
		}
		cout << "请输入用户密码：";
		cin >> current_user.password;
		//检测密码强度，密码强度至少有英文字符以及数字
		bool intensity = CheckIntensity(current_user.password);
		while (!intensity) {
			cout << "密码强度太低，请输入大小写或者是非空特殊字符加强！\n";
			cout << "请重新输入：";
			cin >> current_user.password;
			intensity = CheckIntensity(current_user.password);
		}	
		FILE* logon = fopen(fname, "a");
		if (!logon) {
			cout << "文件操作失败！\n";
			return;
		}
		fprintf(logon, "%s %s\n", current_user.username, current_user.password);
		cout << "注册成功！\n";
		system("pause");
		system("cls");
		fclose(logon);
		Welcome();
		break;
	}
}

void Login() {
	cout << "~~~~~~~~欢迎进入~~~~~~~~\n";
	cout << "~~~~~~用户登录系统~~~~~~\n";
	int cnt = 5;
	while (cnt) {
		cout << "请输入用户账号："; cin >> current_user.username;
		cout << "请输入用户密码："; HidePwd();
		//读取user文件，比较
		FILE* file = fopen(fname, "r");
		bool found = false;
		bool pwd = false;
		while (fscanf(file, "%s %s", read_user.username, read_user.password) != EOF) {
			//账号对密码对
			if (strcmp(read_user.username, current_user.username) == 0 &&
				strcmp(read_user.password, current_user.password) == 0) {
				found = true;
				break;
			}
			//账号对密码错
			else if (strcmp(read_user.username, current_user.username) == 0 &&
				strcmp(read_user.password, current_user.password) != 0)
				pwd = true;
		}
		if (found) {
			cout << "登录成功！\n";
			system("pause");
			system("cls");
			showMenu();
			break;
		}
		else {
			if (pwd) cout << "登录失败，请检查密码是否正确！\n";
			else cout << "登录失败，请检查账号是否正确！\n";
			cout << "您还有" << --cnt << "次机会\n";
		}
	}
	if (!cnt) {
		cout << "由于您多次尝试失败,系统强制退出程序\n";
		exit(0);
	}
}

bool CheckIntensity(const char* s) {
	bool upper;
	bool lower;
	bool digit;
	bool special;
	upper = lower = digit = special = false;
	int check_inten = 0;
	//检测密码中的字符类型
	for (int i = 0; i < strlen(s);++i) {
		if (isupper(s[i]) && !upper) {upper = true; check_inten += 1;}
		else if (islower((s[i])) && !lower) { lower = true; check_inten += 1; }
		else if (isdigit(s[i]) && !digit) {digit = true; check_inten += 1;}
		else if (!isalnum(s[i]) && !special) { special = true; check_inten += 1; }
	}

	return(check_inten >= 3);
}

bool CheckID(const char*username) {
	bool isRepeat = false;
	FILE* file = fopen(fname, "r");
	if (file) {  // 文件存在时才读取
		while (fscanf(file, "%s %s", read_user.username, read_user.password) != EOF) {
			if (strcmp(read_user.username, username) == 0) {
				isRepeat = true;
				break;
			}
		}
		fclose(file);
	}
	return isRepeat;
}

void HidePwd() {
	char ch;
	int i = 0;
	while (true) {
		ch = _getch();
		if (ch == '\n' || ch == '\r')
		{
			putchar('\n');
			break;
		}
		else if (ch == '\b') {
			if (i != 0) {
				i--;
				cout << "\b \b";
			}
		}
		else {
			current_user.password[i] = ch;
			i++;
			putchar('*');
		}
	}
}

void InfroManager() {
	char choice;
	do {
		cout << "——————学生信息管理系统——————\n";
		cout << "1.添加学生信息\n"
			<< "2.删除学生信息\n"
			<< "3.修改学生信息\n"
			<< "4.查询学生信息\n"
			<< "5.展示所有学生\n"
			<< "6.显示学生人数\n"
			<< "q.返回菜单\n";
		cout << "——————学生信息管理系统——————\n";
		cout << "请输入:"; cin >> choice;
		switch (choice) {
		case '1':AddStudent(stu, len); system("pause"); system("cls"); break;
		case '2':DeleteStudent(stu, len); system("pause"); system("cls"); break;
		case '3':ChangeStudent(stu, len); system("pause"); system("cls"); break;
		case '4':LookUpStudent(stu, len); system("pause"); system("cls"); break;
		case '5':ShowInfroStu(stu, len); system("pause"); system("cls"); break;
		case'6':cout << "现在的学生人数为：" << len << "个人\n"; system("pause"); system("cls"); break;
		case'Q':
		case'q':system("cls"); showMenu(); break;
		default:cout << "无效选项\n"; system("pause"); system("cls"); break;
		}
	} while (choice != 'q' && choice != 'Q');
	
}

void ScoreManager() {
	char choice;
	do {
		cout << "<<<<<<<<<学生成绩管理系统>>>>>>>>\n";
		cout << "1.统计考试成绩情况\n"
			<< "2.按单科成绩排序\n"
			<< "3.统计单科分数段和挂科率\n"
			<< "q.返回菜单\n";
		cout << "<<<<<<<<<学生成绩管理系统>>>>>>>>\n";
		cout << "请输入："; cin >> choice;
		switch (choice) {
		case'1':StatisticStudents(stu, len); system("pause"); system("cls"); break;
		case'2':SortOtherScore(stu, len); system("pause"); system("cls"); break;
		case'3':StaPointSegment(stu); system("pause"); system("cls"); break;
		case'Q':
		case'q':system("cls"); showMenu(); break;
		default:cout << "无效选项\n"; system("pause"); system("cls"); break;
		}
	} while (choice != 'q' && choice != 'Q');
}