#ifndef USER_H
#define USER_H

#include <QString>

enum class UserRole {
    ADMIN,
    MANAGER,
    ACCOUNTANT,
    CUSTOMER
};

class User {
private:
    int      m_userId;
    QString  m_username;
    QString  m_password;
    QString  m_fullName;
    UserRole m_role;

    QString  m_firstName;
    QString  m_lastName;
    int      m_age;
    QString  m_sex;
    QString  m_nationalId;
    QString  m_profilePicPath;
    QString  m_educationLevel;
    QString  m_degreeName;

public:
    User() : m_userId(0), m_role(UserRole::CUSTOMER), m_age(0) {}

    User(int id, const QString& username, const QString& password,
         const QString& fullName, UserRole role)
        : m_userId(id), m_username(username), m_password(password),
          m_fullName(fullName), m_role(role), m_age(0) {}

    User(int id, const QString& username, const QString& password,
         const QString& firstName, const QString& lastName,
         int age, const QString& sex, const QString& nationalId,
         const QString& profilePicPath,
         const QString& educationLevel, const QString& degreeName,
         UserRole role)
        : m_userId(id), m_username(username), m_password(password),
          m_fullName(firstName + " " + lastName), m_role(role),
          m_firstName(firstName), m_lastName(lastName),
          m_age(age), m_sex(sex), m_nationalId(nationalId),
          m_profilePicPath(profilePicPath),
          m_educationLevel(educationLevel), m_degreeName(degreeName) {}

    int getUserId() const { return m_userId; }
    QString getUsername() const { return m_username; }
    QString getPassword() const { return m_password; }
    QString getFullName() const { return m_fullName; }
    UserRole getRole() const { return m_role; }
    QString getFirstName() const { return m_firstName; }
    QString getLastName() const { return m_lastName; }
    int getAge() const { return m_age; }
    QString getSex() const { return m_sex; }
    QString getNationalId() const { return m_nationalId; }
    QString getProfilePicPath() const { return m_profilePicPath; }
    QString getEducationLevel() const { return m_educationLevel; }
    QString getDegreeName() const { return m_degreeName; }

    void setUserId(int id) { m_userId = id; }
    void setUsername(const QString& u) { m_username = u; }
    void setPassword(const QString& p) { m_password = p; }
    void setFullName(const QString& n) { m_fullName = n; }
    void setRole(UserRole r) { m_role = r; }
    void setFirstName(const QString& s) { m_firstName = s; m_fullName = m_firstName + " " + m_lastName; }
    void setLastName(const QString& s) { m_lastName = s; m_fullName = m_firstName + " " + m_lastName; }
    void setAge(int a) { m_age = a; }
    void setSex(const QString& s) { m_sex = s; }
    void setNationalId(const QString& s) { m_nationalId = s; }
    void setProfilePicPath(const QString& s) { m_profilePicPath = s; }
    void setEducationLevel(const QString& s) { m_educationLevel = s; }
    void setDegreeName(const QString& s) { m_degreeName = s; }

    static QString roleToString(UserRole role) {
        switch (role) {
            case UserRole::ADMIN:      return "Admin";
            case UserRole::MANAGER:    return "Manager";
            case UserRole::ACCOUNTANT: return "Accountant";
            case UserRole::CUSTOMER:   return "Customer";
            default:                   return "Customer";
        }
    }

    static UserRole stringToRole(const QString& s) {
        QString lower = s.toLower().trimmed();
        if (lower == "admin")      return UserRole::ADMIN;
        if (lower == "manager")    return UserRole::MANAGER;
        if (lower == "accountant") return UserRole::ACCOUNTANT;
        if (lower == "teller")     return UserRole::ACCOUNTANT; // Legacy support
        return UserRole::CUSTOMER;
    }

    QString roleString() const { return roleToString(m_role); }
};

#endif
