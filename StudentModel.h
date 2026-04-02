#pragma once
#include <QAbstractListModel>

struct Student {
    QString name;
    int age;
    QString className;
};

class StudentModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        AgeRole,
        ClassRole
    };

    explicit StudentModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &) const override;
    QVariant data(const QModelIndex &, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE void addStudent(QString name, int age, QString className);
    Q_INVOKABLE void removeStudent(int index);
    Q_INVOKABLE void updateStudent(int index, QString name, int age, QString className);

    Q_INVOKABLE void loadFromFile();
    Q_INVOKABLE void saveToFile();

private:
    QList<Student> m_students;
};