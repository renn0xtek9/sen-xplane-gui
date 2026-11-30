#pragma once
#include <QObject>

#include <utility>

class DummyFrontend : public QObject {
  Q_OBJECT
public:
  explicit DummyFrontend(QObject* parent = nullptr) {
    std::ignore = parent;
  }
};
