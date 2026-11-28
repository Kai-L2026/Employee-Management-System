#include "workManager.h"

WorkManager::WorkManager() {
	ifstream ifs(FILENAME, ios::in);
	if (!ifs.is_open())
	{
		
		this->m_EmpNum = 0;
		this->m_EmpArray = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}

	char ch;
	ifs >> ch;
	if (!ifs.eof())
	{
		
		this->m_EmpNum = 0;
		this->m_EmpArray = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}
	int num=this->get_EmpNum();
	this->m_EmpNum = num;

	this->m_EmpArray = new Worker * [m_EmpNum];
    init_Emp();
}
void WorkManager::Show_Manu()
{
	cout <<"********************************************" << endl;
	cout <<"************* 欢迎使用职工管理系统! **********"<< endl;
	cout <<"************* 0.退出管理程序 *************"<< endl;
	cout <<"************* 1.增加职工信息 *************"<< endl;
	cout <<"************* 2.显示职工信息 *************"<< endl;
	cout <<"************* 3.删除离职职工 *************"<< endl;
	cout <<"************* 4.修改职工信息 *************"<< endl;
	cout <<"************* 5.查找职工信息 *************"<< endl;
	cout <<"************* 6.按照编号排序 *************"<< endl;
	cout <<"************* 7.清空所有文档 *************"<< endl;
	cout <<"******************************************"<< endl;
	cout << endl;
}
void WorkManager::ExitSystem() {
	cout << "欢迎下次使用" << endl;
	system("pause");
	exit(0);
}
void WorkManager::Add_Emp() {
	cout << "请输入添加职工数量：" << endl;
	int AddNum = 0;
	cin >> AddNum;
	if (AddNum > 0) 
	{
		int newSize = this->m_EmpNum + AddNum;
		Worker** newSpace = new  Worker*[newSize];

		if (this->m_EmpArray != NULL) {
			for (int i = 0;i < m_EmpNum;i++) {
				newSpace[i] = this->m_EmpArray[i];
			}
		}
		for (int i = 0;i < AddNum;i++)
		{
			int id;
			string name;
			int dSelect;
			cout << "请输入第" << i + 1 << "个新职工的编号：" << endl;
			cin >> id;
			cout << "请输入第" << i + 1 << "个新职工的姓名：" << endl;
			cin >> name;
			cout << "请选择该职工的岗位:" << endl;
			cout << "1.员工" << endl;
			cout << "2.经理" << endl;
			cout << "3.老板" << endl;
			cin >> dSelect;
			Worker* worker = NULL;
			switch (dSelect)
			{
			case 1:
				worker = new Employee(id, name, 1);
			case 2:
				worker = new Manager(id, name, 2);
			case 3:
				worker = new Boss(id, name, 3);
			default:
				break;
			}
			newSpace[this->m_EmpNum + i] = worker;
		}
		delete[]this->m_EmpArray;
		this->m_EmpArray = newSpace;
		this->m_EmpNum = newSize;
	}
	else 
	{
		cout << "输入数据有误！" << endl;
	}
	this->m_FileIsEmpty = false;
	cout << "成功添加" << AddNum << "名新职工！" << endl;
	this-> save();
	system("pause");
  	system("cls");
}
void WorkManager::save() {
	ofstream ofs(FILENAME, ios::out);

	for (int i = 0;i < this->m_EmpNum;i++)
	{
		ofs << this->m_EmpArray[i]->m_Id << " "
			<< this->m_EmpArray[i]->m_Name << " "
			<< this->m_EmpArray[i]->m_DeptId << endl;
	}
	ofs.close();
}
int WorkManager::get_EmpNum()
{
	ifstream ifs(FILENAME, ios::in);
	int id;
	string name;
	int dId;
	int num = 0;
	while (ifs >> id && ifs >> name && ifs >> dId)
	{
		num++;
	}
	return this->m_EmpNum;
}
void WorkManager::init_Emp()
{
	ifstream ifs(FILENAME, ios::in);
	int id;
	string name;
	int dId;
	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> dId)
	{
		Worker* worker = NULL;
		if (dId == 1)
		{
			worker = new Employee(id, name, dId);
		}
		else if (dId == 2)
		{
			worker = new Manager(id,name, dId);
		}
		else if (dId == 3)
		{
			worker = new Boss(id, name, dId);
		}
		this->m_EmpArray[index] = worker;
		index++;
	}
}
void WorkManager::Show_Emp() {
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或者为空！" << endl;
	}
	else {
		for (int i = 0;i < m_EmpNum;i++) {
			this->m_EmpArray[i]->showInfo();
		}
	}
	system("pause");
	system("cls");
}
int WorkManager::IsExit(int id) {
	int index = -1;
	for (int i = 0;i < this->m_EmpNum;i++) {
		if (this->m_EmpArray[i]->m_Id == id) {
			index = i;
		}
	}
	return index;
}
void WorkManager::Del_Emp() {
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或者为空！" << endl;
	}
	else {
		cout << "请输入想要删除职工号：" << endl;
		int id = 0;
		cin >> id;
		int index = this->IsExit(id);
		if (index != -1) {
			for (int i = index;i < this->m_EmpNum-1;i++) {
				this->m_EmpArray[i] = this->m_EmpArray[i + 1];
			}
			this->m_EmpNum--;
			this->save();
			cout << "删除成功！" << endl;
		}
		else {
			cout << "删除失败，查无此人！" << endl;
		}
	}
	system("pause");
	system("cls");
}
void WorkManager::Mod_Emp() {
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或者为空！" << endl;
	}
	else {
		cout << "请输入修改职工的编号：" << endl;
		int id = 0;
		cin >> id;
		int ret = this->IsExit(id);
		if (ret != -1) {
			delete this->m_EmpArray[ret];
			int newId = 0;
			string newName = " ";
			int dSelect = 0;
			cout << "查到" << id << "号职工，请输入新编号：" << endl;
			cin >> newId;
			cout << "请输入新姓名：" << endl;
			cin >> newName;
			cout << "请输入岗位：" << endl;
			cout << "1.员工" << endl;
			cout << "2.经理" << endl;
			cout << "3.老板" << endl;
			cin >> dSelect;
			Worker* worker = NULL;
			switch (dSelect)
			{
			case 1:
				worker = new Employee(newId, newName, dSelect);
			case 2:
				worker = new Manager(newId, newName, dSelect);
			case 3:
				worker = new Boss(newId, newName, dSelect);
			default:
				break;
			}
			this->m_EmpArray[ret] = worker;
			cout << "修改成功！" << this->m_EmpArray[ret]->m_DeptId << endl;
			this->save();
		}
		else {
			cout << "修改失败，查无此人！" << endl;
		}
	}
	system("pause");
	system("cls");
}
void WorkManager::Find_Emp() {
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或者为空！" << endl;
	}
	else {
		cout << "请选择查找方式：" << endl;
		cout << "1.按职工编号查找" << endl;
		cout << "2.按姓名查找" << endl;
		int select = 0;
		cin >> select;
		if (select == 1) {
			int id;
			cout << "请输入查找职工的编号：" << endl;
			cin >> id;
			int ret = this->IsExit(id);
			if (ret != -1) {
				cout << "查找成功，该职工信息如下：" << endl;
				this->m_EmpArray[ret]->showInfo();
			}
			else {
				cout << "查找失败，查无此人！" << endl;
			}
		}
		else if (select == 2) {
			string name;
			cout << "请输入查找职工的姓名：" << endl;
			cin >> name;
			bool flag= false;
			for (int i = 0;i < this->m_EmpNum;i++) {
				if (this->m_EmpArray[i]->m_Name == name) {
					cout << "查找成功，职工编号为" 
						<< this->m_EmpArray[i]->m_Id
						<< "号的信息如下：" << endl;
					flag = true;
					this->m_EmpArray[i]->showInfo();
				}
			}
			if (flag == false) {
				cout << "查找失败，查无此人！" << endl;
			}
		}
		else {
			cout<< "输入有误！" << endl;
		}
	}
	system("pause");
	system("cls");
}
void WorkManager::Sort_Emp(){
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或者为空！" << endl;
		system("pause");
		system("cls");
	}
	else {
		cout << "请选择排序方式：" << endl;
		cout << "1.按职工号升序" << endl;
		cout << "2.按职工号降序" << endl;
		int select = 0;
		cin >> select;
		for (int i = 0;i < m_EmpNum;i++) {
			int minOrmax = i;
			for (int j = i+1;j < m_EmpNum;j++) {
				if (select == 1) {
					if (this->m_EmpArray[minOrmax] > this->m_EmpArray[j]) {
						minOrmax = j;
					}
				}
				else {
					if (this->m_EmpArray[minOrmax] < this->m_EmpArray[j]) {
						minOrmax = j;
					}
				}
			}
			if (i != minOrmax) {
				Worker* temp = this->m_EmpArray[i];
				this->m_EmpArray[i] = this->m_EmpArray[minOrmax];
				this->m_EmpArray[minOrmax] = temp;
			}
		}
		cout << "排序成功，排序后的结果为" << endl;
		this->save();
		this->Show_Emp();
	}
}
void WorkManager::Clean_File() {
	cout << "确认清空？" << endl;
	cout << "1.确认" << endl;
	cout << "2.返回" << endl;
	int select = 0;
	cin >> select;
	if (select == 1) {
		ofstream ofs(FILENAME, ios::trunc);
		ofs.close();
		if (this->m_EmpArray != NULL) {
			for (int i = 0;i < this->m_EmpNum;i++) {
				if (this->m_EmpArray[i] != NULL) {
					delete this->m_EmpArray[i];
				}
			}
			this->m_EmpNum = 0;
			delete []this->m_EmpArray;
			this->m_EmpArray = NULL;
			this->m_FileIsEmpty = true;
		}
		cout << "清空成功！" << endl;
	}
	system("pause");
	system("cls");
}
WorkManager::~WorkManager() {
	if (this->m_EmpArray != NULL)
	{
		for (int i = 0;i < this->m_EmpNum;i++) {
			if (this->m_EmpArray[i] != NULL) {
				delete this->m_EmpArray[i];
			}
		}
		delete[]this->m_EmpArray;
		this->m_EmpArray = NULL;
	}
}