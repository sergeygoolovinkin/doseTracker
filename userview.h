/*
 * Copyright (c) SoftExpert
 * author: sdaware@mac.com
 */

#ifndef SINGLEITEMVIEW_H
#define SINGLEITEMVIEW_H

#include <QAbstractItemView>
#include <QSqlRecord>
#include <QItemSelection>
#include <QTextBrowser>
#include <QLineEdit>
#include <QProgressBar>
#include <QDateEdit>
#include <QCheckBox>
#include <QRadioButton>
#include <QPlainTextEdit>
#include <QButtonGroup>

class UserView : public QAbstractItemView
{
  Q_OBJECT
  
public:
  UserView( QWidget *parent = 0 );
  
  QModelIndex indexAt( const QPoint &point ) const;
  void scrollTo( const QModelIndex &index, ScrollHint hint = EnsureVisible );
  QRect visualRect( const QModelIndex &index ) const;
  void setModel(QAbstractItemModel *model);
  void setMapping();
  void on_btnReissueDevice_clicked();

protected:
  int horizontalOffset() const;
  bool isIndexHidden( const QModelIndex &index ) const;
  QModelIndex moveCursor( CursorAction cursorAction, Qt::KeyboardModifiers modifiers );
  void setSelection( const QRect &rect, QItemSelectionModel::SelectionFlags flags );
  int verticalOffset() const;
  QRegion visualRegionForSelection( const QItemSelection &selection ) const;

  bool isDataChanged( const QItemSelection &selected );
  void SaveData     ( const QItemSelection &selected );

public slots:
  void reset();
  void AboutToBeReset();

protected slots:
  void dataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight, const QVector<int> &roles = QVector<int>());
  void selectionChanged( const QItemSelection &selected, const QItemSelection &deselected );

private:
  void updateCard(const QModelIndex &topLeft, const QModelIndex &bottomRight);
  //
  void updateDeviceInfoLabel(int personId);

  // связь между "Приборы" и "История приборов"
  void syncDeviceToMainDb(const QString& serial, int personId);

  // загрузка запроса из ресурсов для вычисления накопленной дозы
  QString LoadDoseSelectScript(QString sql_name);


private slots:
    void on_btnAdd_clicked();
    void on_btnDelete_clicked();
    void on_btnSave_clicked();

signals:
    void user_move2newgroup();
    void deviceChanged();
    void userDeleted();
};

#endif // SINGLEITEMVIEW_H
