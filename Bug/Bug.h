// Bug record, status and severity names
const int NEW_BUG = 0, TRIAGED = 1, ASSIGNED = 2, IN_PROGRESS = 3, RESOLVED = 4, CLOSED = 5;
// عملنا struct عشان نقدر نخزن كل بيانات البق في مكان واحد بدل ما نخزنهم في متغيرات منفصلة
struct Bug                           
{
    int id;
    string title;
    int severity; // الخطورة من 1 إلى 4
    int status;   // القيمة اللي هتتخزن من الثوابت اللي فوق
};
string statusName(int s)
{
    if (s == NEW_BUG)
        return "New";
    if (s == TRIAGED)
        return "Triaged";
    if (s == ASSIGNED)
        return "Assigned";
    if (s == IN_PROGRESS)
        return "In Progress";
    if (s == RESOLVED)
        return "Resolved";
    if (s == CLOSED)
        return "Closed";
    return "Unknown";
}
string severityName(int sev)
{
    if (sev == 1)
        return "Low";
    if (sev == 2)
        return "Medium";
    if (sev == 3)
        return "High";
    if (sev == 4)
        return "Critical";
    return "?";
}