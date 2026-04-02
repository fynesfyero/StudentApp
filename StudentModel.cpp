#include "StudentModel.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>

StudentModel::StudentModel(QObject *parent)
    : QAbstractListModel(parent) {}

int StudentModel::rowCount(const QModelIndex &) const {
    return m_students.size();
}

QVariant StudentModel::data(const QModelIndex &index, int role) const {
    const Student &s = m_students[index.row()];

    if (role == NameRole) return s.name;
    if (role == AgeRole) return s.age;
    if (role == ClassRole) return s.className;

    return {};
}

QHash<int, QByteArray> StudentModel::roleNames() const {
    return {
        {NameRole, "name"},
        {AgeRole, "age"},
        {ClassRole, "className"}
    };
}

void StudentModel::addStudent(QString name, int age, QString className) {
    beginInsertRows({}, m_students.size(), m_students.size());
    m_students.append({name, age, className});
    endInsertRows();
    saveToFile();
}

void StudentModel::removeStudent(int index) {
    if (index < 0 || index >= m_students.size()) return;

    beginRemoveRows({}, index, index);
    m_students.removeAt(index);
    endRemoveRows();
    saveToFile();
}

void StudentModel::updateStudent(int index, QString name, int age, QString className) {
    if (index < 0 || index >= m_students.size()) return;

    m_students[index] = {name, age, className};
    emit dataChanged(this->index(index), this->index(index));
    saveToFile();
}

void StudentModel::saveToFile() {
    QJsonArray arr;

    for (auto &s : m_students) {
        QJsonObject obj;
        obj["name"] = s.name;
        obj["age"] = s.age;
        obj["class"] = s.className;
        arr.append(obj);
    }

    QFile file("students.json");
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(arr).toJson());
    }
}

void StudentModel::loadFromFile() {
    QFile file("students.json");
    if (!file.open(QIODevice::ReadOnly)) return;

    QJsonArray arr = QJsonDocument::fromJson(file.readAll()).array();

    beginResetModel();
    m_students.clear();

    for (auto val : arr) {
        QJsonObject obj = val.toObject();
        m_students.append({
            obj["name"].toString(),
            obj["age"].toInt(),
            obj["class"].toString()
        });
    }

    endResetModel();
}