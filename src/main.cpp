#define F_RECORDS_PATH "data/records"
#define F_TABLES_PATH_PREF "data/tables/"

#include<bits/stdc++.h>
#include<fstream>

using namespace std;

vector<string> readFile(string path){
	ifstream ifs(path);
	vector<string> content;
	string line;
	while (getline(ifs, line)){
		content.push_back(line);
	}
	ifs.close();
	return content;
}
bool writeFile(string path, vector<string> content){
	ofstream ofs(path);
	if(!ofs.is_open()){
		return 0;
	}
	for (auto i : content){
		ofs << i << '\n';
	}
	ofs.close();
	return 1;
}
int stringToInt(string s){
	int x = 0, f = 1, i = 0;
	while (i < s.size() && s[i] < '0' || s[i] > '9'){
		if (s[i] == '-'){
			f = -1;
		}
		i++;
	}
	while (i < s.size() && '0' <= s[i] && s[i] <= '9'){
		x = x * 10 + s[i] - 48;
		i++;
	}
	return x * f;
}
class Table{
public:
	vector<string> columns;
	vector<vector<int>> table;
	bool readFromFile(string path){
		auto content = readFile(path);
		if (content.size() <= 2){
			return 0;
		}
		int m = stringToInt(content[0]);
		int n = stringToInt(content[1]);
		this->columns.clear();
		for (int i = 2; i < 2 + m && i < content.size(); i++){
			this->columns.push_back(content[i]);
		}
		this->table.clear();
		for (int i = 0; i < n; i++){
			this->table.push_back(vector<int>());
			for (int j = 0; j < m; j++){
				if (2 + m + i * m + j >= content.size()){
					break;
				}
				this->table[i].push_back(stringToInt(content[2 + m + i * m + j]));
			}
		}
		return 1;
	}
	void writeToFile(string path){
		vector<string> content;
		content.push_back(to_string(this->columns.size()));
		content.push_back(to_string(this->columns.size() ? this->table[0].size() : 0));
		for (auto i : this->columns){
			content.push_back(i);
		}
		for(int i = 0; i < this->columns.size(); i++){
			for (auto j : this->table[i]){
				content.push_back(to_string(j));
			}
		}
		writeFile(path, content);
	}
	void showTable(){
		if (!this->columns.size()){
			cout << "Table is empty." << '\n';
			return;
		}
		for (auto i : this->columns){
			cout << i << " ";
		}
		cout << '\n';
		if (!this->table[0].size()){
			cout << "No Data!" << '\n';
			return;
		}
		for (int i = 0; i < this->table[0].size(); i++){
			for (int j = 0; j < this->columns.size(); j++){
				cout << this->table[j][i] << " ";
			}
			cout << '\n';
		}
	}
};

signed main(){
	auto records = readFile(F_RECORDS_PATH);
	map<string, Table> records_mp;
	while (1){
		cout << ">> ";
		string op;
		cin >> op;
		if (op == "list"){
			for (int i = 0; i < records.size(); i++){
				printf("%3d - ", i + 1);
				cout << records[i] << '\n';
			}
		}
		else if (op == "create"){
			string name;
			cin >> name;
			records.push_back(name);
			records_mp[name] = Table();
			records_mp[name].writeToFile(F_TABLES_PATH_PREF + name);
		}
		else if (op == "del"){
			string name;
			cin >> name;
			int f = 0;
			for (int i = 0; i < records.size(); i++){
				if (records[i] == name){
					records.erase(records.begin() + i);
					i--;
					f++;
				}
			}
			cout << "Deleted " << f << " elements" << '\n';
		}
		else if (op == "exit"){
			break;
		}
		else if (op == "show"){
			string name;
			cin >> name;
			if (!records_mp.count(name)){
				records_mp[name].readFromFile(F_TABLES_PATH_PREF + name);
			}
			cout << '\n';
			records_mp[name].showTable();
			cout << '\n';
		}
		else if (op == "add_column"){
			string name;
			cin >> name;
			string col;
			cin >> col;
			if (!records_mp.count(name)){
				records_mp[name].readFromFile(F_TABLES_PATH_PREF + name);
			}
			if (records_mp[name].columns.size()){
				records_mp[name].table.push_back(vector<int>(records_mp[name].table[0].size()));
			}
			else{
				records_mp[name].table.push_back(vector<int>());
			}
			records_mp[name].columns.push_back(col);
			records_mp[name].writeToFile(F_TABLES_PATH_PREF + name);
			cout << " + 1 new column to " << name << "." << '\n';
		}
		else if (op == "add_data"){
			string name;
			cin >> name;
			if (!records_mp.count(name)){
				records_mp[name].readFromFile(F_TABLES_PATH_PREF + name);
			}
			for(int i = 0; i < records_mp[name].columns.size(); i++){
				records_mp[name].table[i].push_back(0);
			}
			records_mp[name].writeToFile(F_TABLES_PATH_PREF + name);
			cout << " + 1 new row to " << name << "." << '\n';
		}
		else{
			cout << "Invalid" << '\n';
		}
	}
	writeFile(F_RECORDS_PATH, records);
	return 0;
}