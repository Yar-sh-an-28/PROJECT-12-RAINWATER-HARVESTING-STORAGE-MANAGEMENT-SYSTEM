#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cctype>
#include <iomanip>
#include<stdexcept>
#include<cmath>
using namespace std;
struct Building{
    int id;
    string name;
    double roofArea;};
struct Tank{
    int id;
    string name;
    double capacity;
    double currentLevel;
    string maintenanceStatus;};
struct Rainfall{
    int buildingsId;
    int tankId;
    string date;
    double rainfallMm;
    double roofAreaAtRecording;};
struct Usage{
    int tankId;
    string purpose;
    double litersUsed;
    string date;};
string trimWhitespace(const string& s){
    size_t start=0;
    while(start<s.length()&&isspace(static_cast<unsigned char>(s[start]))){
        start++;
    }
    size_t end=s.length();
    while(end>start&&isspace(static_cast<unsigned char>(s[end-1]))){
        end--;
    }
    return s.substr(start,end-start);}
bool isValidIntToken(const string& raw){
    string s=trimWhitespace(raw);
    if(s.empty()){
        return false;
    }
    size_t start=0;
    if(s[0]=='-'||s[0]=='+'){
        if(s.length()==1){
            return false;
        }
        start=1;
    }
    for(size_t i=start;i<s.length();i++){
        if(!isdigit(static_cast<unsigned char>(s[i]))){
            return false;
        }
    }
    return true;
}
bool isValidDoubleToken(const string& raw){
    string s=trimWhitespace(raw);
    if(s.empty()){
        return false;
    }
    size_t start=0;
    if(s[0]=='-'||s[0]=='+'){
        if(s.length()==1){
            return false;
        }
        start=1;
    }
    size_t expPos=s.length();
    for(size_t i=start;i<s.length();i++){
        if(s[i]=='e'||s[i]=='E'){
            expPos=i;
            break;
        }
    }
    int dotCount=0;
    bool hasMantissaDigit=false;
    for(size_t i=start;i<expPos;i++)
    {
        if(s[i]=='.')
        {
            dotCount++;
            if(dotCount>1)
            {
                return false;
            }
        }
        else if(isdigit(static_cast<unsigned char>(s[i])))
        {
            hasMantissaDigit=true;
        }
        else{
            return false;
        }
    }
    if(!hasMantissaDigit)
    {
        return false;
    }
    if(expPos<s.length())
    {
        size_t expStart=expPos+1;
        if(expStart>=s.length())
        {
            return false;
        }
        if(s[expStart]=='-'||s[expStart]=='+')
        {
            expStart++;
        }
        if(expStart>=s.length())
        {
            return false;
        }
        for(size_t i=expStart;i<s.length();i++)
        {
            if(!isdigit(static_cast<unsigned char>(s[i])))
            {
                return false;
            }
        }
    }
    return true;
}
bool readIntInput(int& value)
{
    string line;
    if(!getline(cin,line))
    {
        return false;
    }
    string trimmed=trimWhitespace(line);
    if(!isValidIntToken(trimmed))
    {
        cout<<"Invalid numeric input.\n";
        return false;
    }
    try
    {
        value=stoi(trimmed);
        return true;
    }
    catch(const out_of_range& e)
    {
        cout<<"Integer value is too large.\n";
        return false;
    }
    catch(const exception& e)
    {
        cout<<"Invalid integer input.\n";
        return false;
    }
}
bool readDoubleInput(double& value)
{
    string line;
    if(!getline(cin,line))
    {
        return false;
    }
    string trimmed=trimWhitespace(line);
    if(!isValidDoubleToken(trimmed))
    {
        cout<<"Invalid numeric input.\n";
        return false;
    }
    try
    {
        value=stod(trimmed);
        if(!isfinite(value))
        {
            cout<<"Number is too large.\n";
            return false;
        }
        return true;
    }
    catch(const out_of_range& e)
    {
        cout<<"Number is out of range.\n";
        return false;
    }
    catch(const exception& e)
    {
        cout<<"Invalid decimal input.\n";
        return false;
    }}
bool safeIntConversion(const string& s,int& value) 
{
    try {
        if (!isValidIntToken(s))
            return false;
        value = stoi(trimWhitespace(s));
        return true;
    }
    catch (const exception&) 
    {
        return false;
    }
}
bool safeDoubleConversion(const string& s,double& value)
{
    try
    {
        if(!isValidDoubleToken(s))
            return false;
        value = stod(trimWhitespace(s));
        return isfinite(value);
    }
    catch (const exception&)
    {
        return false;
    }
}
string escapeCsv(const string& text){
    string result="\"";
    for(size_t i=0;i<text.length();i++){
        if(text[i]=='"'){
            result+="\"\"";
        }
        else{
            result+=text[i];
        }
    }
    result+="\"";
    return result;
}
bool parseCsvLine(const string& line,vector<string>& fields){
    fields.clear();
    string current="";
    bool inQuotes=false;
    for(size_t i=0;i<line.length();i++){
        char ch=line[i];
        if(inQuotes){
            if(ch=='"'){
                if(i+1<line.length()&&line[i+1]=='"'){
                    current+='"';
                    i++;
                }
                else{
                    inQuotes=false;
                }
            }
            else{
                current+=ch;
            }
        }
        else{
            if(ch=='"'){
                inQuotes=true;
            }
            else if(ch==','){
                fields.push_back(current);
                current="";
            }
            else{
                current+=ch;
            }
        }
    }
    if(inQuotes){
        return false;
    }
    fields.push_back(current);
    return true;
}
bool isLeapYear(int year){
    if(year%400==0){
        return true;
    }
    if(year%100==0){
        return false;
    }
    return (year%4==0);
}
bool isValidDate(const string& date){
    if(date.length()!=10||date[4]!='-'||date[7]!='-'){
        return false;
    }
    for(size_t i=0;i<date.length();i++){
        if(i==4||i==7){
            continue;
        }
        if(!isdigit(static_cast<unsigned char>(date[i]))){
            return false;
        }
    }
    int year=stoi(date.substr(0,4));
    int month=stoi(date.substr(5,2));
    int day=stoi(date.substr(8,2));
    if(year<1900||year>2100||month<1||month>12){
        return false;
    }
    int maxDays=31;
    if(month==4||month==6||month==9||month==11){
        maxDays=30;
    }
    else if(month==2){
        if(isLeapYear(year)){
            maxDays=29;
        }
        else{
            maxDays=28;
        }
    }
    if(day<1||day>maxDays){
        return false;
    }
    return true;
}
bool isDuplicateTank(const vector<Tank>& tanks,int id){
    for(size_t i=0;i<tanks.size();i++){
        if(tanks[i].id==id){
            return true;
        }
    }
    return false;
}
bool isDuplicateBuilding(const vector<Building>& buildings,int id){
    for(size_t i=0;i<buildings.size();i++){
        if(buildings[i].id==id){
            return true;
        }
    }
    return false;
}
void saveBuildings(const vector<Building>& buildings){
    ofstream outFile("buildings.txt");
    if(!outFile){
        cout<<"Error in opening buildings.txt.\n";
        return;
    }
    outFile<<setprecision(17);
    for(size_t i=0;i<buildings.size();i++){
        outFile<<buildings[i].id<<","<<escapeCsv(buildings[i].name)<<","<<buildings[i].roofArea<<"\n";
    }
    outFile.close();
    cout<<"Buildings saved successfully.\n";
}
void loadBuildings(vector<Building>& buildings){
    ifstream inFile("buildings.txt");
    if(!inFile){
        cout<<"No saved building file is found.\n";
        return;
    }
    buildings.clear();
    string line;
    int lineNum=0;
    while(getline(inFile,line)){
        lineNum++;
        if(line.empty()){
            continue;
        }
        vector<string> fields;
        if(!parseCsvLine(line,fields)||fields.size()!=3){
            cout<<"Skipping malformed line "<<lineNum<<" in buildings.txt.\n";
            continue;
        }
        int id;
        double area;
        if(!safeIntConversion(fields[0],id) || !safeDoubleConversion(fields[2],area))
        {
            cout << "Skipping corrupted numeric data on line " << lineNum << " in buildings.txt.\n";
            continue;
        }
        Building b;
        b.id = id;
        b.name = trimWhitespace(fields[1]);
        b.roofArea = area;
        if(b.id<=0||b.name.empty()||b.roofArea<=0){
            cout<<"Skipping invalid building values on line "<<lineNum<<" in buildings.txt.\n";
            continue;
        }
        if(isDuplicateBuilding(buildings,b.id))
        {
            cout<<"Skipping duplicate building ID on line "<<lineNum<<".\n";
            continue;
        }
        buildings.push_back(b);
    }
    inFile.close();
    cout<<"Buildings loaded successfully.\n";
}
void saveTanks(const vector<Tank>& tanks){
    ofstream outFile("tanks.txt");
    if(!outFile){
        cout<<"Error in opening tanks.txt.\n";
        return;
    }
    outFile<<setprecision(17);
    for(size_t i=0;i<tanks.size();i++){
        outFile<<tanks[i].id<<","<<escapeCsv(tanks[i].name)<<","<<tanks[i].capacity<<","<<tanks[i].currentLevel<<","<<escapeCsv(tanks[i].maintenanceStatus)<<"\n";
    }
    outFile.close();
    cout<<"Tanks saved successfully.\n";
}
void loadTanks(vector<Tank>& tanks){
    ifstream inFile("tanks.txt");
    if(!inFile){
        cout<<"No saved tank file is found.\n";
        return;
    }
    tanks.clear();
    string line;
    int lineNum=0;
    while(getline(inFile,line)){
        lineNum++;
        if(line.empty()){
            continue;
        }
        vector<string> fields;
        if(!parseCsvLine(line,fields)||(fields.size()!=4&&fields.size()!=5)){
            cout<<"Skipping malformed line "<<lineNum<<" in tanks.txt.\n";
            continue;
        }
        int id;
        double capacity, currentLevel;
        if(!safeIntConversion(fields[0],id) || !safeDoubleConversion(fields[2],capacity) || !safeDoubleConversion(fields[3],currentLevel))
        {
            cout<<"Skipping corrupted numeric data on line "<<lineNum<<" in tanks.txt.\n";
            continue;
        }
        Tank t;
        t.id = id;
        t.name = trimWhitespace(fields[1]);
        t.capacity = capacity;
        t.currentLevel = currentLevel;
        if(fields.size()==5 && !trimWhitespace(fields[4]).empty()){
            t.maintenanceStatus=trimWhitespace(fields[4]);
        }
        else{
            t.maintenanceStatus="Normal";
        }
        if(t.maintenanceStatus!="Normal" && t.maintenanceStatus!="Needs Cleaning" && t.maintenanceStatus!="Repair")
        {
            cout<<"Skipping invalid maintenance status on line "<<lineNum<<" in tanks.txt.\n";
            continue;
        }
        if(t.id<=0||t.name.empty()||t.capacity<=0||t.currentLevel<0||t.currentLevel>t.capacity){
            cout<<"Skipping invalid tank values on line "<<lineNum<<" in tanks.txt.\n";
            continue;
        }
        if(isDuplicateTank(tanks,t.id))
        {
            cout<<"Skipping duplicate tank ID on line "<<lineNum<<".\n";
            continue;
        }
        tanks.push_back(t);
    }
    inFile.close();
    cout<<"Tanks loaded successfully.\n";
}
void saveRainfalls(const vector<Rainfall>& rainfalls){
    ofstream outFile("rainfalls.txt");
    if(!outFile){
        cout<<"Error in opening rainfalls.txt.\n";
        return;
    }
    outFile<<setprecision(17);
    for(size_t i=0;i<rainfalls.size();i++){
        outFile<<rainfalls[i].buildingsId<<","<<rainfalls[i].tankId<<","<<escapeCsv(rainfalls[i].date)<<","<<rainfalls[i].rainfallMm<<","<<rainfalls[i].roofAreaAtRecording<<"\n";
    }
    outFile.close();
    cout<<"Rainfalls saved successfully.\n";
}
void loadRainfalls(vector<Rainfall>& rainfalls,const vector<Building>& buildings){
    ifstream inFile("rainfalls.txt");
    if(!inFile){
        cout<<"No saved rainfall file is found.\n";
        return;
    }
    rainfalls.clear();
    string line;
    int lineNum=0;
    while(getline(inFile,line)){
        lineNum++;
        if(line.empty()){
            continue;
        }
        vector<string> fields;
        if(!parseCsvLine(line,fields)||(fields.size()!=4 && fields.size()!=5)){
            cout<<"Skipping malformed line "<<lineNum<<" in rainfalls.txt.\n";
            continue;
        }
        int buildingId, tankId;
        double rainfall;
        double roofArea;
        if(!safeIntConversion(fields[0],buildingId) || !safeIntConversion(fields[1],tankId) || !safeDoubleConversion(fields[3],rainfall))
        {
            cout<<"Skipping corrupted numeric data on line "<<lineNum<<" in rainfalls.txt.\n";
            continue;
        }
        if(fields.size()==5)
        {
            if(!safeDoubleConversion(fields[4],roofArea))
            {
                cout<<"Skipping invalid roof area on line "<<lineNum<<" in rainfalls.txt.\n";
                continue;
            }
        }
        else
        {
            bool buildingFound=false;
            for(const auto& b : buildings)
            {
                if(b.id==buildingId)
                {
                    roofArea=b.roofArea;
                    buildingFound=true;
                    break;
                }
            }
            if(!buildingFound)
            {
                cout<<"Skipping rainfall record with missing building.\n";
                continue;
            }
        }
        Rainfall r;
        r.buildingsId=buildingId;
        r.tankId=tankId;
        r.date=trimWhitespace(fields[2]);
        r.rainfallMm=rainfall;
        r.roofAreaAtRecording=roofArea;
        if(r.buildingsId<=0||r.tankId<=0||!isValidDate(r.date)||r.rainfallMm<=0 ||r.roofAreaAtRecording<=0){
            cout<<"Skipping invalid rainfall record on line "<<lineNum<<" in rainfalls.txt.\n";
            continue;
        }
        rainfalls.push_back(r);
    }
    inFile.close();
    cout<<"Rainfalls loaded successfully.\n";
}
void saveUsages(const vector<Usage>& usages){
    ofstream outFile("usages.txt");
    if(!outFile){
        cout<<"Error in opening usages.txt.\n";
        return;
    }
    outFile<<setprecision(17);
    for(size_t i=0;i<usages.size();i++){
        outFile<<usages[i].tankId<<","<<escapeCsv(usages[i].purpose)<<","<<usages[i].litersUsed<<","<<escapeCsv(usages[i].date)<<"\n";
    }
    outFile.close();
    cout<<"Usages saved successfully.\n";
}
void loadUsages(vector<Usage>& usages){
    ifstream inFile("usages.txt");
    if(!inFile){
        cout<<"No saved usage file is found.\n";
        return;
    }
    usages.clear();
    string line;
    int lineNum=0;
    while(getline(inFile,line)){
        lineNum++;
        if(line.empty()){
            continue;
        }
        vector<string> fields;
        if(!parseCsvLine(line,fields)||(fields.size()!=3&&fields.size()!=4)){
            cout<<"Skipping malformed line "<<lineNum<<" in usages.txt.\n";
            continue;
        }
        int tankId;
        double litersUsed;
        if(!safeIntConversion(fields[0],tankId) || !safeDoubleConversion(fields[2],litersUsed)) 
        {
            cout<<"Skipping corrupted numeric data on line "<<lineNum<<" in usages.txt.\n";
            continue;
        }
        Usage u;
        u.tankId = tankId;
        u.purpose = trimWhitespace(fields[1]);
        u.litersUsed = litersUsed;
        if(fields.size()==4){
            u.date=trimWhitespace(fields[3]);
        }
        else{
            u.date="1900-01-01";
        }
        if(u.tankId<=0||u.purpose.empty()||u.litersUsed<=0 ||!isValidDate(u.date))
        {
            cout<<"Skipping invalid usage record on line "<<lineNum<<" in usages.txt.\n";
            continue;
        }
        usages.push_back(u);
    }
    inFile.close();
    cout<<"Usages loaded successfully.\n";
}
void validateTankCapacity(double capacity)
{
    if(capacity<=0 || !isfinite(capacity))
    {
        throw invalid_argument("Tank capacity must be positive.");
    }
}
int main(){
    const double RUNOFF_COEFFICIENT=0.85;
    vector<Building> buildings;
    loadBuildings(buildings);
    vector<Tank> tanks;
    loadTanks(tanks);
    vector<Rainfall> rainfalls;
    loadRainfalls(rainfalls,buildings);
    vector<Usage> usages;
    loadUsages(usages);
    for(auto it=usages.begin(); it != usages.end(); )
    {
        bool tankExists = false;
        for(const auto& t : tanks)
        {
            if(t.id==it->tankId)
            {
                tankExists=true;
                break;
            }
        }
        if(!tankExists)
        {
            cout<<"Invalid usage record removed. Tank ID "<< it->tankId << " does not exist.\n";
            it=usages.erase(it);
        }
        else
        {
            ++it;
        }
    }
    for(auto it=rainfalls.begin(); it != rainfalls.end(); )
    {
        bool buildingExists=false;
        bool tankExists=false;
        for(const auto& b : buildings)
        {
            if(b.id==it->buildingsId)
            {
                buildingExists=true;
                break;
            }
        }
        for(const auto& t : tanks)
        {
            if(t.id==it->tankId)
            {
                tankExists=true;
                break;
            }
        }
        if(!buildingExists || !tankExists)
        {
            cout<<"Invalid rainfall record removed.\n";
            it=rainfalls.erase(it);
        }
        else
        {
            ++it;
        }
    }
    vector<bool>sessionUsageFlags;
    sessionUsageFlags.resize(usages.size(),false);
    double sessionCollected=0.0;
    double sessionOverflow=0.0;
    double sessionUsed=0.0;
    int choice=0;
    do{
        cout<<"\n\n1.Add Building";
        cout<<"\n2.Display Buildings";
        cout<<"\n3.Search Buildings";
        cout<<"\n4.Add Tank";
        cout<<"\n5.Display Tanks";
        cout<<"\n6.Record Water Usage";
        cout<<"\n7.Record Rainfall";
        cout<<"\n8.Modify Building";
        cout<<"\n9.Search Tank";
        cout<<"\n10.Modify Tank";
        cout<<"\n11.Summary Report";
        cout<<"\n12.Update Maintenance Status";
        cout<<"\n13.Cancel Water Usage";
        cout<<"\n14.Partial Usage Update";
        cout<<"\n15.Exit";
        cout<<"\n16.Filtered Summary";
        cout<<"\n17.Sort Records";
        cout<<"\n18.Filter Records";
        cout<<"\nEnter your choice:";
        if(!readIntInput(choice))
        {
            if(cin.eof())
            {
                cout<<"\nInput ended. Saving data and exiting.\n";
                saveBuildings(buildings);
                saveTanks(tanks);
                saveRainfalls(rainfalls);
                saveUsages(usages);
                break;
            }
            continue;
        }
        if(choice==1)
        {
            cout<<"\nAdd Building is selected."<<endl;
            int newBuilding_id;
            cout<<"New Building ID:";
            if(!readIntInput(newBuilding_id)){
                continue;
            }
            if(newBuilding_id<=0){
                cout<<"Building ID must be positive.\n";
                continue;
            }
            if(isDuplicateBuilding(buildings,newBuilding_id)){
                cout<<"Building ID is duplicate.\n";
                continue;
            }
            string newBuilding_name;
            cout<<"New Building Name:";
            getline(cin,newBuilding_name);
            newBuilding_name=trimWhitespace(newBuilding_name);
            if(newBuilding_name.empty()){
                cout<<"Name cannot be empty.\n";
                continue;
            }
            double newBuilding_roofArea;
            cout<<"New Building Roof Area:";
            if(!readDoubleInput(newBuilding_roofArea)){
                continue;
            }
            if(newBuilding_roofArea<=0){
                cout<<"Roof area should be greater than zero.\n";
                continue;
            }
            Building newBuilding;
            newBuilding.id=newBuilding_id;
            newBuilding.name=newBuilding_name;
            newBuilding.roofArea=newBuilding_roofArea;
            buildings.push_back(newBuilding);
            cout<<"New building is successfully added.\n";
        }
        else if(choice==2)
        {
            cout<<"\nDisplay Buildings is selected."<<endl;
            if(buildings.empty()){
                cout<<"No buildings have been registered.\n";
            }
            else{
                for(size_t i=0;i<buildings.size();i++){
                    cout<<"ID:"<<buildings[i].id<<endl;
                    cout<<"Name:"<<buildings[i].name<<endl;
                    cout<<"Roof Area:"<<buildings[i].roofArea<<endl;
                }
            }
        }
        else if(choice==3)
        {
            cout<<"\nSearch Buildings is selected.\n";
            if(buildings.empty()){
                cout<<"No buildings available.\n";
                continue;
            }
            int SearchId;
            cout<<"Enter search id:";
            if(!readIntInput(SearchId)){
                continue;
            }
            if(SearchId<=0){
                cout<<"Building ID must be positive.\n";
                continue;
            }
            bool found=false;
            for(size_t i=0;i<buildings.size();i++){
                if(buildings[i].id==SearchId){
                    cout<<"ID:"<<buildings[i].id<<endl;
                    cout<<"Name:"<<buildings[i].name<<endl;
                    cout<<"Roof Area:"<<buildings[i].roofArea<<endl;
                    found=true;
                    break;
                }
            }
            if(!found){
                cout<<"Building is not found.\n";
            }
        }
        else if(choice==4)
        {
            cout<<"\nAdd Tank is selected.\n";
            int newTank_id;
            cout<<"New Tank ID:";
            if(!readIntInput(newTank_id)){
                continue;
            }
            if(newTank_id<=0){
                cout<<"Tank ID must be positive.\n";
                continue;
            }
            if(isDuplicateTank(tanks,newTank_id)){
                cout<<"Tank ID is duplicate.\n";
                continue;
            }
            string newTank_name;
            cout<<"New Tank Name:";
            getline(cin,newTank_name);
            newTank_name=trimWhitespace(newTank_name);
            if(newTank_name.empty()){
                cout<<"Name cannot be empty.\n";
                continue;
            }
            double newTank_capacity;
            cout<<"New Tank Capacity:";
            if(!readDoubleInput(newTank_capacity)){
                continue;
            }
            try
            {
                validateTankCapacity(newTank_capacity);
            }
            catch(const exception& e)
            {
                cout<<e.what()<<endl;
                continue;
            }
            double newTank_currentLevel;
            cout<<"New Tank Current Water Level:";
            if(!readDoubleInput(newTank_currentLevel)){
                continue;
            }
            if(newTank_currentLevel<0||newTank_currentLevel>newTank_capacity){
                cout<<"Water Level does not exist within tank capacity.\n";
                continue;
            }
            Tank newTank;
            newTank.id=newTank_id;
            newTank.name=newTank_name;
            newTank.capacity=newTank_capacity;
            newTank.currentLevel=newTank_currentLevel;
            newTank.maintenanceStatus="Normal";
            tanks.push_back(newTank);
            cout<<"New Tank is successfully added.\n";
        }
        else if(choice==5)
        {
            cout<<"\nDisplay Tanks is selected.\n";
            if(tanks.empty()){
                cout<<"No tanks have been added.\n";
            }
            else{
                for(size_t i=0;i<tanks.size();i++){
                    cout<<"\nID:"<<tanks[i].id<<endl;
                    cout<<"Name:"<<tanks[i].name<<endl;
                    cout<<"Capacity:"<<tanks[i].capacity<<endl;
                    cout<<"Current Water:"<<tanks[i].currentLevel<<endl;
                    cout<<"Maintenance Status:"<<tanks[i].maintenanceStatus<<endl;
                }
            }
        }
        else if(choice==6)
        {
            cout<<"\nRecord Water Usage is selected.\n";
            if(tanks.empty()){
                cout<<"No tanks available.\n";
                continue;
            }
            int tankId;
            cout<<"ID of Tank used:";
            if(!readIntInput(tankId)){
                continue;
            }
            if(tankId<=0){
                cout<<"Tank ID must be positive.\n";
                continue;
            }
            bool found=false;
            size_t tIndex=0;
            for(size_t i=0;i<tanks.size();i++){
                if(tanks[i].id==tankId){
                    found=true;
                    tIndex=i;
                    break;
                }
            }
            if(!found){
                cout<<"Tank ID not found.\n";
                continue;
            }
            double litersUsed;
            cout<<"Liters used:";
            if(!readDoubleInput(litersUsed)){
                continue;
            }
            if(litersUsed<=0){
                cout<<"Water Usage must be greater than zero.\n";
                continue;
            }
            if(litersUsed>tanks[tIndex].currentLevel){
                cout<<"Not enough water in tank.\n";
                continue;
            }
            string purpose;
            cout<<"Purpose is what ? Gardening (or) Cleaning :";
            getline(cin,purpose);
            purpose=trimWhitespace(purpose);
            if(purpose.empty()){
                cout<<"Purpose can't be empty.\n";
                continue;
            }
            string uDate;
            cout<<"Enter Date (YYYY-MM-DD):";
            getline(cin,uDate);
            uDate=trimWhitespace(uDate);
            if(!isValidDate(uDate)){
                cout<<"Invalid date.\n";
                continue;
            }
            tanks[tIndex].currentLevel-=litersUsed;
            Usage u;
            u.tankId=tankId;
            u.purpose=purpose;
            u.litersUsed=litersUsed;
            u.date=uDate;
            usages.push_back(u);
            sessionUsageFlags.push_back(true);
            sessionUsed+=u.litersUsed;
            cout<<"Usage is Recorded.\n";
            cout<<"Remaining water level is "<<tanks[tIndex].currentLevel<<"\n";
        }
        else if(choice==7)
        {
            cout<<"\nRecord Rainfall is selected.\n";
            if(buildings.empty()||tanks.empty()){
                cout<<"Both buildings and tanks must exist before recording rainfall.\n";
                continue;
            }
            int bId;
            cout<<"Building ID:";
            if(!readIntInput(bId)){
                continue;
            }
            if(bId<=0){
                cout<<"Building ID must be positive.\n";
                continue;
            }
            bool buildingFound=false;
            size_t bIndex=0;
            for(size_t i=0;i<buildings.size();i++){
                if(buildings[i].id==bId){
                    buildingFound=true;
                    bIndex=i;
                    break;
                }
            }
            if(!buildingFound){
                cout<<"Building ID is not found.\n";
                continue;
            }
            int tId;
            cout<<"Tank ID:";
            if(!readIntInput(tId)){
                continue;
            }
            if(tId<=0){
                cout<<"Tank ID must be positive.\n";
                continue;
            }
            bool tankFound=false;
            size_t tIndex=0;
            for(size_t i=0;i<tanks.size();i++){
                if(tanks[i].id==tId){
                    tankFound=true;
                    tIndex=i;
                    break;
                }
            }
            if(!tankFound){
                cout<<"Tank ID is not found.\n";
                continue;
            }
            string date;
            cout<<"Enter Date (YYYY-MM-DD):";
            getline(cin,date);
            date=trimWhitespace(date);
            if(!isValidDate(date)){
                cout<<"Invalid date.\n";
                continue;
            }
            double rainMm;
            cout<<"Rain Fall in mm:";
            if(!readDoubleInput(rainMm)){
                continue;
            }
            if(rainMm<=0){
                cout<<"Rainfall must be greater than zero.\n";
                continue;
            }
            double harvested=buildings[bIndex].roofArea*rainMm*RUNOFF_COEFFICIENT;
            if(!isfinite(harvested))
            {
                cout<<"Calculated harvested water is too large.\n";
                continue;
            }
            double availableSpace=tanks[tIndex].capacity-tanks[tIndex].currentLevel;
            double added=0.0;
            double overflow=0.0;
            if(harvested>availableSpace){
                added=availableSpace;
                overflow=harvested-availableSpace;
                tanks[tIndex].currentLevel=tanks[tIndex].capacity;
            }
            else{
                added=harvested;
                tanks[tIndex].currentLevel+=added;
            }
            sessionCollected+=added;
            sessionOverflow+=overflow;
            Rainfall r;
            r.buildingsId=bId;
            r.tankId=tId;
            r.date=date;
            r.rainfallMm=rainMm;
            r.roofAreaAtRecording=buildings[bIndex].roofArea;
            rainfalls.push_back(r);
            cout<<"Harvested Rainwater (with "<<RUNOFF_COEFFICIENT<<" runoff):"<<harvested<<" Liters\n";
            cout<<"Liters Added to Tank:"<<added<<endl;
            if(overflow>0){
                cout<<"Tank is full. Overflow Water:"<<overflow<<" Liters\n";
            }
            cout<<"New tank level:"<<tanks[tIndex].currentLevel<<"\n";
        }
        else if(choice==8)
        {
            cout<<"\nModify Building is selected.\n";
            if(buildings.empty()){
                cout<<"No buildings available.\n";
                continue;
            }
            int targetId;
            cout<<"Building ID to Modify:";
            if(!readIntInput(targetId)){
                continue;
            }
            if(targetId<=0){
                cout<<"Building ID must be positive.\n";
                continue;
            }
            bool found=false;
            size_t bIndex=0;
            for(size_t i=0;i<buildings.size();i++){
                if(buildings[i].id==targetId){
                    found=true;
                    bIndex=i;
                    break;
                }
            }
            if(!found){
                cout<<"Building is not found.\n";
                continue;
            }
            string newName;
            cout<<"New Building Name:";
            getline(cin,newName);
            newName=trimWhitespace(newName);
            if(newName.empty()){
                cout<<"Name cannot be empty. Modification cancelled.\n";
                continue;
            }
            double newArea;
            cout<<"New Roof Area:";
            if(!readDoubleInput(newArea)){
                continue;
            }
            if(newArea<=0){
                cout<<"Roof area must be greater than zero. Modification cancelled.\n";
                continue;
            }
            buildings[bIndex].name=newName;
            buildings[bIndex].roofArea=newArea;
            cout<<"Buildings updated successfully.\n";
        }
        else if(choice==9)
        {
            cout<<"\nSearch Tank is selected.\n";
            if(tanks.empty()){
                cout<<"No tanks available.\n";
                continue;
            }
            int searchId;
            cout<<"Enter search id:";
            if(!readIntInput(searchId)){
                continue;
            }
            if(searchId<=0){
                cout<<"Tank ID must be positive.\n";
                continue;
            }
            bool found=false;
            for(size_t i=0;i<tanks.size();i++){
                if(tanks[i].id==searchId){
                    cout<<"ID:"<<tanks[i].id<<endl;
                    cout<<"Name:"<<tanks[i].name<<endl;
                    cout<<"Capacity:"<<tanks[i].capacity<<endl;
                    cout<<"Current Water Level:"<<tanks[i].currentLevel<<endl;
                    cout<<"Maintenance Status:"<<tanks[i].maintenanceStatus<<endl;
                    found=true;
                    break;
                }
            }
            if(!found){
                cout<<"Tank is not found.\n";
            }
        }
        else if(choice==10)
        {
            cout<<"\nModify Tank is selected.\n";
            if(tanks.empty()){
                cout<<"No tanks available.\n";
                continue;
            }
            int targetId;
            cout<<"Enter Tank ID to modify:";
            if(!readIntInput(targetId)){
                continue;
            }
            if(targetId<=0){
                cout<<"Tank ID must be positive.\n";
                continue;
            }
            bool found=false;
            size_t tIndex=0;
            for(size_t i=0;i<tanks.size();i++){
                if(tanks[i].id==targetId){
                    found=true;
                    tIndex=i;
                    break;
                }
            }
            if(!found){
                cout<<"Tank is not found.\n";
                continue;
            }
            string newName;
            cout<<"New Tank Name:";
            getline(cin,newName);
            newName=trimWhitespace(newName);
            if(newName.empty()){
                cout<<"Name cannot be empty. Modification cancelled.\n";
                continue;
            }
            double newCapacity;
            cout<<"New Tank Capacity:";
            if(!readDoubleInput(newCapacity)){
                continue;
            }
            if(newCapacity<=0){
                cout<<"Capacity must be greater than zero. Modification cancelled.\n";
                continue;
            }
            double newLevel;
            cout<<"New Water Level:";
            if(!readDoubleInput(newLevel)){
                continue;
            }
            if(newLevel<0||newLevel>newCapacity){
                cout<<"Water limit does not exist. Modification cancelled.\n";
                continue;
            }
            tanks[tIndex].name=newName;
            tanks[tIndex].capacity=newCapacity;
            tanks[tIndex].currentLevel=newLevel;
            cout<<"Tanks updated successfully.\n";
        }
        else if(choice==11)
        {
            cout<<"Summary Report is selected.\n";
            double totalRoofArea=0.0;
            for(size_t i=0;i<buildings.size();i++){
                totalRoofArea+=buildings[i].roofArea;
            }
            double totalTankCapacity=0.0;
            double totalCurrentWater=0.0;
            for(size_t i=0;i<tanks.size();i++){
                totalTankCapacity+=tanks[i].capacity;
                totalCurrentWater+=tanks[i].currentLevel;
            }
            double recordedRainVolume=0.0;
            for(size_t i=0;i<rainfalls.size();i++)
            {
                recordedRainVolume+=rainfalls[i].roofAreaAtRecording*rainfalls[i].rainfallMm*RUNOFF_COEFFICIENT;
            }
            double recordedUsageVolume=0.0;
            for(size_t i=0;i<usages.size();i++){
                recordedUsageVolume+=usages[i].litersUsed;
            }
            cout<<"\n-----SUMMARY REPORTS-----\n";
            cout<<"Session Water Collected:"<<sessionCollected<<" Liters\n";
            cout<<"Session Water Used:"<<sessionUsed<<" Liters\n";
            cout<<"Session Overflow of Water:"<<sessionOverflow<<" Liters\n";
            cout<<"Current Total Water in Tanks:"<<totalCurrentWater<<" Liters\n";
            cout<<"Total Building Roof Area:"<<totalRoofArea<<"\n";
            cout<<"Total Tank Capacity:"<<totalTankCapacity<<" Liters\n";
            cout<<"All Recorded Rain Harvest Potential (with "<<RUNOFF_COEFFICIENT<<" runoff):"<<recordedRainVolume<<" Liters\n";
            cout<<"All Recorded Water Usage:"<<recordedUsageVolume<<" Liters\n";
            cout<<"\n-----TANK STATUS AND MAINTENANCE-----\n";
            if(tanks.empty()){
                cout<<"No tank available.\n";
            }
            else{
                for(size_t i=0;i<tanks.size();i++){
                    cout<<"Tank:"<<tanks[i].name<<"(ID:"<<tanks[i].id<<") | Level:"<<tanks[i].currentLevel<<"/"<<tanks[i].capacity<<" Liters\n";
                    cout<<"Maintenance Status:"<<tanks[i].maintenanceStatus<<"\n";
                    if(tanks[i].currentLevel>=tanks[i].capacity){
                        cout<<"Maintenance: Tank full - check overflow / clean filter.\n";
                    }
                    else if(tanks[i].currentLevel<=0){
                        cout<<"Maintenance: Tank empty - inspect tank / outlet.\n";
                    }
                    else{
                        cout<<"Maintenance: Normal operation.\n";
                    }
                }
            }
        }
        else if(choice==12)
        {
            cout<<"Update Maintenance Status is selected.\n";
            if(tanks.empty()){
                cout<<"No tanks available.\n";
                continue;
            }
            int targetId;
            cout<<"Tank ID:";
            if(!readIntInput(targetId)){
                continue;
            }
            if(targetId<=0){
                cout<<"Tank ID must be positive.\n";
                continue;
            }
            bool found=false;
            size_t tIndex=0;
            for(size_t i=0;i<tanks.size();i++){
                if(tanks[i].id==targetId){
                    found=true;
                    tIndex=i;
                    break;
                }
            }
            if(!found){
                cout<<"Tank is not found.\n";
                continue;
            }
            cout<<"Allowed Statuses: Normal, Needs Cleaning, Repair\n";
            cout<<"Enter new maintenance status:";
            string newStatus;
            getline(cin,newStatus);
            newStatus=trimWhitespace(newStatus);
            if(newStatus=="Normal"||newStatus=="Needs Cleaning"||newStatus=="Repair"){
                tanks[tIndex].maintenanceStatus=newStatus;
                cout<<"Maintenance Status updated successfully.\n";
            }
            else{
                cout<<"Invalid maintenance status.Update cancelled.\n";
            }
        }
        else if(choice==13)
        {
            if(usages.empty()){
                cout<<"No water usage records found.\n";
                continue;
            }
            for(size_t i=0;i<usages.size();i++){
                cout<<(i+1)<<". Tank ID:"<<usages[i].tankId<<" | Purpose:"<<usages[i].purpose<<" | Liters Used:"<<usages[i].litersUsed<<" | Date:"<<usages[i].date<<"\n";
            }
            int recordNum;
            cout<<"Enter usage number to cancel(1 to "<<usages.size()<<"):";
            if(!readIntInput(recordNum)){
                continue;
            }
            if(recordNum<1||recordNum>static_cast<int>(usages.size())){
                cout<<"Invalid selection. Cancellation cancelled.\n";
                continue;
            }
            size_t uIndex=static_cast<size_t>(recordNum-1);
            bool tankFound=false;
            for(size_t j=0;j<tanks.size();j++)
            {
                if(tanks[j].id==usages[uIndex].tankId)
                {
                    tankFound=true;
                    double requestedRefund=usages[uIndex].litersUsed;
                    double actualRefund=0.0;
                    double discardedOverflow=0.0;
                    double spaceAvailable=tanks[j].capacity-tanks[j].currentLevel;
                    if(spaceAvailable<0){
                        spaceAvailable=0;
                    }
                    if(requestedRefund>spaceAvailable){
                        actualRefund=spaceAvailable;
                        discardedOverflow=requestedRefund-spaceAvailable;
                        tanks[j].currentLevel=tanks[j].capacity;
                    }
                    else{
                        actualRefund=requestedRefund;
                        tanks[j].currentLevel+=actualRefund;
                    }
                    if(sessionUsageFlags[uIndex])
                    {
                        sessionUsed-=usages[uIndex].litersUsed;
                        if(sessionUsed<0.0)
                        {
                            sessionUsed=0.0;
                        }
                    }
                    cout<<"Refunded:"<<actualRefund<<" Liters";
                    if(discardedOverflow>0)
                    {
                        cout<<" ("<<discardedOverflow<<" Liters exceeded tank capacity and could not be stored)";
                    }
                    cout<<"\nUpdated tank level:"<<tanks[j].currentLevel<<"\n";
                    break;
                }
            }
            if(!tankFound)
            {
                cout<<"Associated tank not found. Cancellation cancelled to protect record.\n";
                continue;
            }
            usages.erase(usages.begin()+uIndex);
            sessionUsageFlags.erase(sessionUsageFlags.begin()+uIndex);
            cout<<"Water usage record cancelled.\n";
        }
        else if(choice==14)
        {
            if(usages.empty()){
                cout<<"No water usage records found.\n";
                continue;
            }
            for(size_t i=0;i<usages.size();i++){
                cout<<(i+1)<<". Tank ID:"<<usages[i].tankId<<" | Purpose:"<<usages[i].purpose<<" | Liters Used:"<<usages[i].litersUsed<<" | Date:"<<usages[i].date<<"\n";
            }
            int recordNum;
            cout<<"Enter usage number to update (1 to "<<usages.size()<<"):";
            if(!readIntInput(recordNum)){
                continue;
            }
            if(recordNum<1||recordNum>static_cast<int>(usages.size())){
                cout<<"Invalid selection. Update cancelled.\n";
                continue;
            }
            size_t uIndex=static_cast<size_t>(recordNum-1);
            double oldLiters=usages[uIndex].litersUsed;
            double newLiters;
            cout<<"Enter new liters used:";
            if(!readDoubleInput(newLiters)){
                continue;
            }
            if(newLiters<=0){
                cout<<"Liters used must be greater than zero.\n";
                continue;
            }
            string newPurpose;
            cout<<"Enter new purpose or press Enter to keep the old purpose:";
            getline(cin,newPurpose);
            newPurpose=trimWhitespace(newPurpose);
            if(newPurpose.empty()){
                newPurpose=usages[uIndex].purpose;
            }
            bool tankFound=false;
            for(size_t j=0;j<tanks.size();j++)
            {
                if(tanks[j].id==usages[uIndex].tankId)
                {
                    tankFound=true;
                    if(newLiters>oldLiters)
                    {
                        double extraWater=newLiters-oldLiters;
                        if(extraWater>tanks[j].currentLevel)
                        {
                            cout<<"Not enough water in tank. Update cancelled.\n";
                            break;
                        }
                        tanks[j].currentLevel-=extraWater;
                    }
                    else if(newLiters<oldLiters)
                    {
                        double refund=oldLiters-newLiters;
                        double availableSpace=tanks[j].capacity-tanks[j].currentLevel;
                        if(refund>availableSpace)
                        {
                            double excess=refund-availableSpace;
                            refund=availableSpace;
                            cout<<excess<<" Liters could not be returned because the tank is full.\n";
                        }
                        tanks[j].currentLevel+=refund;
                    }
                    if(sessionUsageFlags[uIndex])
                    {
                        sessionUsed=sessionUsed-oldLiters+newLiters;
                    }
                    usages[uIndex].litersUsed=newLiters;
                    usages[uIndex].purpose=newPurpose;
                    cout<<"Water usage updated successfully.\n";
                    cout<<"Updated tank level: "<<tanks[j].currentLevel<<" Liters\n";
                    break;
                }
            }
            if(!tankFound)
            {
                cout<<"Tank is not found. Update cancelled.\n";
            }
        }
        else if(choice==15)
        {
            cout<<"Exit is selected."<<endl;
            cout<<"Program exits.\n";
            saveBuildings(buildings);
            saveTanks(tanks);
            saveRainfalls(rainfalls);
            saveUsages(usages);
        }
        else if(choice==16)
        {
            cout<<"\nFiltered Summary is selected.\n";
            string searchDate;
            cout<<"Enter Date (YYYY-MM-DD):";
            getline(cin,searchDate);
            if(!isValidDate(searchDate))
            {
                cout<<"Invalid date.\n";
                continue;
            }
            double totalRainfall=0.0;
            double totalUsage=0.0;
            bool found=false;
            cout<<"\n--- FILTERED SUMMARY ---\n";
            for(size_t i=0;i<rainfalls.size();i++)
            {
                if(rainfalls[i].date==searchDate)
                {
                    double harvested=
                    rainfalls[i].roofAreaAtRecording*rainfalls[i].rainfallMm*RUNOFF_COEFFICIENT;
                    totalRainfall+=harvested;
                    found=true;
                }
            }
            for(size_t i=0;i<usages.size();i++)
            {
                if(usages[i].date==searchDate)
                {
                    totalUsage+=usages[i].litersUsed;
                    found=true;
                }
            }
            if(found)
            {
                cout<<"Date:"<<searchDate<<endl;
                cout<<"Total Rainfall Harvested:"<<totalRainfall<<" Liters\n";
                cout<<"Total Water Used:"<<totalUsage<<" Liters\n";
            }
            else
            {
                cout<<"No records found for this date.\n";
            }
        }
        else if(choice==17)
        {
            cout<<"\nSorting Records is selected.\n";
            cout<<"\n1.Sort Buildings by ID";
            cout<<"\n2.Sort Tanks by ID";
            cout<<"\n3.Sort Usage Records by Date";
            int sortChoice;
            cout<<"\nEnter your choice:";
            if(!readIntInput(sortChoice))
            {
                continue;
            }
            if(sortChoice==1)
            {
                for(size_t i=0;i<buildings.size();i++)
                {
                    for(size_t j=0;j+1<buildings.size()-i;j++)
                    {
                        if(buildings[j].id>buildings[j+1].id)
                        {
                            swap(buildings[j],buildings[j+1]);
                        }
                    }
                }
                cout<<"Buildings sorted by ID successfully.\n";
                for(const auto& b:buildings)
                {
                    cout<<"ID:"<<b.id<<" Name:"<<b.name<<" Roof Area:"<<b.roofArea<<"\n";
                }
            }
            else if(sortChoice==2)
            {
                for(size_t i=0;i<tanks.size();i++)
                {
                    for(size_t j=0;j+1<tanks.size()-i;j++)
                    {
                        if(tanks[j].id>tanks[j+1].id)
                        {
                            swap(tanks[j],tanks[j+1]);
                        }
                    }
                }
                cout<<"Tanks sorted by ID successfully.\n";
                for(const auto& t:tanks)
                {
                    cout<<"ID:"<<t.id<<" Name:"<<t.name<<" Capacity:"<<t.capacity<<"\n";
                }
            }
            else if(sortChoice==3)
            {
                for(size_t i=0;i<usages.size();i++)
                {
                    for(size_t j=0;j+1<usages.size()-i;j++)
                    {
                        if(usages[j].date>usages[j+1].date)
                        {
                            swap(usages[j],usages[j+1]);
                            swap(sessionUsageFlags[j],sessionUsageFlags[j+1]);
                        }
                    }
                }
                cout<<"Usage records sorted by date successfully.\n";
                for(const auto& u:usages)
                {
                    cout<<"Date:"<<u.date<<" Tank ID:"<<u.tankId<<" Purpose:"<<u.purpose<<" Liters:"<<u.litersUsed<<"\n";
                }
            }
            else
            {
                cout<<"Invalid sorting choice.\n";
            }
        }
        else if(choice==18)
        {
            cout<<"\nFiltering Records is selected.\n";
            cout<<"\n1.Filter Tanks by Maintenance Status";
            cout<<"\n2.Filter Usage by Purpose";
            cout<<"\n3.Filter Usage by Date";
            int filterChoice;
            cout<<"\nEnter your choice:";
            if(!readIntInput(filterChoice))
            {
                continue;
            }
            bool found=false;
            if(filterChoice==1)
            {
                string status;
                cout<<"Enter Maintenance Status:";
                getline(cin,status);
                for(const auto& t:tanks)
                {
                    if(t.maintenanceStatus==status)
                    {
                        cout<<"\nTank ID:"<<t.id;
                        cout<<"\nTank Name:"<<t.name;
                        cout<<"\nCapacity:"<<t.capacity;
                        cout<<"\nMaintenance Status:"<<t.maintenanceStatus<<"\n";
                        found=true;
                    }
                }
            }
            else if(filterChoice==2)
            {
                string purpose;
                cout<<"Enter Purpose:";
                getline(cin,purpose);
                for(const auto& u:usages)
                {
                    if(u.purpose==purpose)
                    {
                        cout<<"\nTank ID:"<<u.tankId;
                        cout<<"\nPurpose:"<<u.purpose;
                        cout<<"\nLiters Used:"<<u.litersUsed;
                        cout<<"\nDate:"<<u.date<<"\n";
                        found=true;
                    }
                }
            }
            else if(filterChoice==3)
            {
                string date;
                cout<<"Enter Date (YYYY-MM-DD):";
                getline(cin,date);
                if(!isValidDate(date))
                {
                    cout<<"Invalid date.\n";
                    continue;
                }
                for(const auto& u:usages)
                {
                    if(u.date==date)
                    {
                        cout<<"\nTank ID:"<<u.tankId;
                        cout<<"\nPurpose:"<<u.purpose;
                        cout<<"\nLiters Used:"<<u.litersUsed;
                        cout<<"\nDate:"<<u.date<<"\n";
                        found=true;
                    }
                }
            }
            else
            {
                cout<<"Invalid filtering choice.\n";
                continue;
            }
            if(!found)
            {
                cout<<"No matching records found.\n";
            }
        }
        else{
            cout<<"Invalid Choice."<<endl;
        }
    }while(choice!=15);
    return 0;
}