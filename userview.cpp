/*
 * Copyright (c) SoftExpert
 * author: sdaware@mac.com
 */

#include <QScrollBar>
#include <QGridLayout>
#include <QtSql>
#include <QMessageBox>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QFormLayout>
#include <QDialogButtonBox>

#include "db.h"
#include "devicedatabase.h"

#include "userview.h"
#include "treecombobox.h"

UserView::UserView( QWidget *parent ) : QAbstractItemView( parent )
{


//  layout->addWidget( frmUsr, 0, 0 );

}

void UserView::setMapping()
{

}

QString UserView::LoadDoseSelectScript(QString sql_name)
{
    QString query;

    //загружаем скрипт создания БД из ресурсов
    //QFile script(QString(":/text/resources/data/%1.sql").arg(sql_name));
    QFile script(QString(":/text/%1").arg(sql_name));
    if (!script.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QString err = script.errorString();
        qDebug() << QString::fromUtf8("Не удалось зачитать скрипт создания базы данных");
    }

    QTextStream in(&script);
    QString line = in.readLine();
    while (!line.isNull())
    {
        query.append(line);
        line = in.readLine();
    }

    return query;
}


void UserView::setModel(QAbstractItemModel *model)
{
    QAbstractItemView::setModel(model);
    connect(model, SIGNAL(modelAboutToBeReset()), this, SLOT(AboutToBeReset()));
}

QRect UserView::visualRect( const QModelIndex &index ) const
{
  if( selectionModel()->selection().indexes().count() != 1 )
    return QRect();
    
  if( currentIndex() != index )
    return QRect();
    
  return rect();  
}

QRegion UserView::visualRegionForSelection( const QItemSelection &selection ) const
{
  if( selection.indexes().count() != 1 )
    return QRect();
    
  if( currentIndex() != selection.indexes()[0] )
    return QRect();
    
  return rect();
}

bool UserView::isIndexHidden( const QModelIndex &index ) const
{
  if( selectionModel()->selection().indexes().count() != 1 )
    return true;
    
  if( currentIndex() != index )
    return true;
    
  return false;
}

QModelIndex UserView::indexAt( const QPoint &point ) const
{
  if( selectionModel()->selection().indexes().count() != 1 )
    return QModelIndex();
    
  return currentIndex();  
}

int UserView::horizontalOffset() const
{
  return horizontalScrollBar()->value();
}

int UserView::verticalOffset() const
{
  return verticalScrollBar()->value();
}

QModelIndex UserView::moveCursor( CursorAction cursorAction, Qt::KeyboardModifiers modifiers )
{
  return currentIndex();
}

void UserView::setSelection( const QRect &rect, QItemSelectionModel::SelectionFlags flags )
{
  // do nothing
}

void UserView::scrollTo( const QModelIndex &index, ScrollHint hint )
{
  // cannot scroll
}

void UserView::dataChanged( const QModelIndex &topLeft, const QModelIndex &bottomRight, const QVector<int> &roles )
{
  QAbstractItemView::dataChanged( topLeft, bottomRight, roles );
}

bool UserView::isDataChanged(const QItemSelection &selected)
{
    bool ret = false;
    QModelIndexList indexes = selected.indexes();
    QModelIndex index;

        ret = findChild<QLineEdit*>("edtFirstname")->isModified() | findChild<QLineEdit*>("edtMiddlename")->isModified() | findChild<QLineEdit*>("edtSurname")->isModified();
        ret |= findChild<QLineEdit*>("edtPost")->isModified() | findChild<QLineEdit*>("edtPersonalnum")->isModified();
        ret |= findChild<QLineEdit*>("edtMilitarynum")->isModified();
        foreach(index, indexes)
        {
           switch(index.column())
           {
               case 4:
               {
                  // колонка  sex пользователя
                   QComboBox* sex = findChild<QComboBox*>("cmbSex");
                   ret |= sex->currentIndex() == model()->data(index).toInt() ? false : true;
               }
                   break;
               case 5:
               {
                  // колонка  birthday пользователя
                   QDateEdit* birthday = findChild<QDateEdit*>("edtBirth");
                   ret |= birthday->date().toString("yyyy-MM-dd") == model()->data(index).toString() ? false : true;
               }
                   break;
               case 9:
               {
                  // колонка  flightcrew пользователя
                   QCheckBox* line = findChild<QCheckBox*>("chkFligthcrew");
                   ret |= (int)line->isChecked() == model()->data(index).toInt() ? false : true;
               }
                   break;
               case 10:
               {
                  // колонка  class пользователя
                   QRadioButton* line = findChild<QRadioButton*>("rdbClassA");
                   QButtonGroup* group = line->group();
                   ret |= group->checkedId() == model()->data(index).toInt() ? false : true;
               }
                   break;
               case 11:
               {
                  // колонка  post пользователя
                   QPlainTextEdit* line = findChild<QPlainTextEdit*>("edtComment");
                   ret |= findChild<QPlainTextEdit*>("edtComment")->toPlainText() == model()->data(index).toString() ? false : true;
               }
                   break;
               case 12:
               {
                  // колонка  rankId пользователя
                   QComboBox* line = findChild<QComboBox*>("cmbRank");
                   ret |= line->currentText() == model()->data(index).toString() ? false : true;
               }
                  break;
               case 13:
               {
                  // колонка  groupId пользователя
                   TreeComboBox* line = findChild<TreeComboBox*>("cmbGroup");
                   int d = line->currentData().toInt();
                   int x = line->currentIndex();
                   int a = line->itemData(line->currentIndex(), Qt::UserRole).toInt();
                   int b = model()->data(index).toInt();
                   ret |= line->itemData(line->currentIndex(), Qt::UserRole).toInt() == model()->data(index).toInt() ? false : true;
               }
                  break;

           }
        }

    return ret;
}

// сохраняем измененные данные военнослужащего
void UserView::SaveData( const QItemSelection &selected)
{
    QModelIndexList indexes = selected.indexes();
    QModelIndex index;

    index = indexes.at(13);
    int old_groupId = model()->data(index).toInt();

    foreach(index, indexes)
    {
       switch(index.column())
       {
       case 1:
       {
          // колонка с firstname пользователя
           QLineEdit* line = findChild<QLineEdit*>("edtFirstname");
           model()->setData(index, QVariant(line->text()));
       }
           break;
       case 2:
       {
          // колонка с middlename пользователя
           QLineEdit* line = findChild<QLineEdit*>("edtMiddlename");
           model()->setData(index, QVariant(line->text()));
       }
           break;
       case 3:
       {
          // колонка с surname пользователя
           QLineEdit* line = findChild<QLineEdit*>("edtSurname");
           model()->setData(index, QVariant(line->text()));
       }
           break;
       case 4:
       {
          // колонка  sex пользователя
           QComboBox* sex = findChild<QComboBox*>("cmbSex");
           model()->setData(index, QVariant(sex->currentIndex()));
       }
           break;
       case 5:
       {
          // колонка  birthday пользователя
           QDateEdit* birthday = findChild<QDateEdit*>("edtBirth");
           model()->setData(index, QVariant(birthday->date().toString("yyyy-MM-dd")));
       }
           break;
       case 6:
       {
          // колонка personaln  пользователя
           QLineEdit* line = findChild<QLineEdit*>("edtPersonalnum");
           model()->setData(index, QVariant(line->text()));
       }
           break;
       case 7:
       {
          // колонка  militaryn пользователя
           QLineEdit* line = findChild<QLineEdit*>("edtMilitarynum");
           model()->setData(index, QVariant(line->text()));
       }
           break;
       case 8:
       {
          // колонка  post пользователя
           QLineEdit* line = findChild<QLineEdit*>("edtPost");
           model()->setData(index, QVariant(line->text()));
       }
           break;
       case 9:
       {
          // колонка  flightcrew пользователя
           QCheckBox* line = findChild<QCheckBox*>("chkFligthcrew");
           model()->setData(index, QVariant(line->isChecked()));
       }
           break;
       case 10:
       {
          // колонка  class пользователя
           QRadioButton* line = findChild<QRadioButton*>("rdbClassA");
           QButtonGroup* group = line->group();
           model()->setData(index, QVariant(group->checkedId()));
       }
           break;
       case 11:
       {
          // колонка  post пользователя
           QPlainTextEdit* line = findChild<QPlainTextEdit*>("edtComment");
           model()->setData(index, QVariant(line->toPlainText()));
       }
           break;
       case 12:
       {
          // колонка  rankId пользователя
           QComboBox* line = findChild<QComboBox*>("cmbRank");
           model()->setData(index, QVariant(line->currentIndex()+1));
       }
          break;
       case 13:
       {
          // колонка  groupId пользователя
           TreeComboBox* line = findChild<TreeComboBox*>("cmbGroup");
           model()->setData(index, line->itemData(line->currentIndex(), Qt::UserRole));
       }
          break;
       }

    }
    dynamic_cast<QSqlTableModel*>(model())->submitAll();
    // если военнослужащего перевели в другое подразделение надо обновить дерево подразделений
    if(old_groupId != model()->data(index).toInt())
    {
        emit user_move2newgroup();
    }
}

void UserView::selectionChanged( const QItemSelection &selected, const QItemSelection &deselected )
{
    qDebug() << "### selectionChanged";
  if(isDataChanged(deselected))
  {
      QMessageBox::StandardButton reply;

      reply = QMessageBox::question(this, "Сохранить", "Сохранить изменения?",
          QMessageBox::Save | QMessageBox::Discard );

      if (reply == QMessageBox::Save)
      {
          SaveData(deselected);
      }
      else
          if (reply == QMessageBox::Discard)
          {
              // toDo
          }

  }

  QModelIndexList indexes = selected.indexes();
  QModelIndex index;

  foreach(index, indexes)
  {
     switch(index.column())
     {
         case 0:
         {
             // колонка с id пользователя
                 int i = model()->data(index).toInt();
                 //текстовое отображение
                 updateDeviceInfoLabel(i);
             // ищем прибор связанный с данным пользователем
                 QSqlDatabase& db = VirtualDB().getDB();
                 QSqlQuery  userInform(db);
                 QString device2User("Select Devices.id as did, DevEvent.event_date as sd, Devices.serial_number as sn, Devices.typeId as tid FROM DevEvent INNER JOIN Devices ON (DevEvent.deviceId = Devices.id AND DevEvent.userId = Devices.cuserId) WHERE DevEvent.event = 100 AND Devices.cuserId = ?");
                 userInform.prepare(device2User);
                 userInform.addBindValue(model()->data(index).toInt());

                 QTextBrowser* device_params = findChild<QTextBrowser*>("textBrowser");

                 QString msg("Выдан -------------- № --------- Тип --------");

                 device_params->setText( msg );
                 if (userInform.exec())
                     while(userInform.next())
                     {
                         // если прибор выдан военнослужащему
                         //msg = QString("Выдан %1 № %2 Тип %3").arg(userInform.value("sd").toString().mid(0, 10)).arg(userInform.value("sn").toString()).arg((userInform.value("tid").toInt() == 0) ? QString("Д-16-01") : QString("Д-16-02"));
                         msg = QString("Выдан <span style=\" color:#0000ff;\">%1</span> № <span style=\" color:#0000ff;\">%2</span> Тип <span style=\" color:#0000ff;\">%3</span>").arg(userInform.value("sd").toString().mid(0, 10)).arg(userInform.value("sn").toString()).arg((userInform.value("tid").toInt() == 0) ? QString("Д-16-01") : QString("Д-16-02"));
                         device_params->setText( msg );
                     }

                 // расчет накопленной дозы для военнослужащего на текущую дату
                 QTextEdit* txtDose = findChild<QTextEdit*>("txtDose");
                 txtDose->setText( "" );
                 QString str_select = LoadDoseSelectScript("user_dose").arg(model()->data(index).toInt());
                 userInform.prepare(str_select);
                 if (userInform.exec())
                     while(userInform.next())
                     {
                         // если прибор выдан военнослужащему
                         msg = QString("Гамма %1 мЗв.  Нейтроны %2 мГр").arg(userInform.value("doseG").toFloat()).arg(userInform.value("doseN").toFloat());
                         txtDose->setText( msg );
                     }

         }
             break;
         case 1:
         {
            // колонка с firstname пользователя
             QLineEdit* line = findChild<QLineEdit*>("edtFirstname");
             line->setText(model()->data(index).toString());
         }
             break;
         case 2:
         {
            // колонка с middlename пользователя
             QLineEdit* line = findChild<QLineEdit*>("edtMiddlename");
             line->setText(model()->data(index).toString());
         }
             break;
         case 3:
         {
            // колонка с surname пользователя
             QLineEdit* line = findChild<QLineEdit*>("edtSurname");
             line->setText(model()->data(index).toString());
         }
             break;
         case 4:
         {
            // колонка  sex пользователя
             QComboBox* sex = findChild<QComboBox*>("cmbSex");
             sex->setCurrentIndex(model()->data(index).toInt());
         }
             break;
         case 5:
         {
            // колонка  birthday пользователя
             QDateEdit* birthday = findChild<QDateEdit*>("edtBirth");
             birthday->setDate(QDate::fromString( model()->data(index).toString(), "yyyy-MM-dd" ));
         }
             break;
         case 6:
         {
            // колонка personaln  пользователя
             QLineEdit* line = findChild<QLineEdit*>("edtPersonalnum");
             line->setText(model()->data(index).toString());
         }
             break;
         case 7:
         {
            // колонка  militaryn пользователя
             QLineEdit* line = findChild<QLineEdit*>("edtMilitarynum");
             line->setText(model()->data(index).toString());
         }
             break;
         case 8:
         {
            // колонка  post пользователя
             QLineEdit* line = findChild<QLineEdit*>("edtPost");
             line->setText(model()->data(index).toString());
         }
             break;
         case 9:
         {
            // колонка  flightcrew пользователя
             QCheckBox* line = findChild<QCheckBox*>("chkFligthcrew");
             line->setChecked(model()->data(index).toInt());
         }
             break;
         case 10:
         {
            // колонка  class пользователя
             QRadioButton* line1 = findChild<QRadioButton*>("rdbClassA");
             QRadioButton* line2 = findChild<QRadioButton*>("rdbClassB");
             if(model()->data(index).toInt() == 0)
             {
                line1->setChecked(true);
                line2->setChecked(false);
             }
             else
             {
                line2->setChecked(true);
                line1->setChecked(false);
             }
         }
             break;
         case 11:
         {
            // колонка  post пользователя
             QPlainTextEdit* line = findChild<QPlainTextEdit*>("edtComment");
             line->setPlainText(model()->data(index).toString());
         }
             break;
         case 12:
         {
            // колонка  rankId пользователя
             QComboBox* line = findChild<QComboBox*>("cmbRank");
             line->setCurrentText(model()->data(index).toString());
         }
            break;
         case 13:
         {
            // колонка  groupId пользователя
             TreeComboBox* line = findChild<TreeComboBox*>("cmbGroup");
             QModelIndexList modelIndexes = line->model()->match(
                         line->model()->index(0, 0),
                         Qt::UserRole,
                         model()->data(index),
                         -1,
                         Qt::MatchRecursive);

             if(modelIndexes.count() > 0)
             {
                 QModelIndex index = modelIndexes.first();

                 line->setRootModelIndex(index.parent());
                 line->setCurrentIndex(index.row());
             }
             else
             {
                 line->setRootModelIndex(QModelIndex().parent());
                 line->setCurrentIndex(0);
             }
         }
            break;
     }
  }

  // изменение состояния ProgressBar положение текущей выбранной записи
  QModelIndexList idxs = selectionModel()->selectedRows();
  QProgressBar* pbr = findChild<QProgressBar*>("prbRecPosition");
  if(pbr != nullptr)
  {
      if(idxs.count() > 0)
        pbr->setValue(((idxs.at(0).row() + 1) * 100 / model()->rowCount()));
      else
        pbr->setValue(0);
  }

  // СБРОС ФЛАГОВ МОДИФИКАЦИИ
  QLineEdit* le = findChild<QLineEdit*>("edtFirstname");
  if (le) le->setModified(false);
  le = findChild<QLineEdit*>("edtMiddlename");
  if (le) le->setModified(false);
  le = findChild<QLineEdit*>("edtSurname");
  if (le) le->setModified(false);
  le = findChild<QLineEdit*>("edtPost");
  if (le) le->setModified(false);
  le = findChild<QLineEdit*>("edtPersonalnum");
  if (le) le->setModified(false);
  le = findChild<QLineEdit*>("edtMilitarynum");
  if (le) le->setModified(false);

  if(selected.count() == 0)
  {
      // мы не стоим на записи. надо запретить все элементы кромке стрелок вперед, назад и новый
      QList<QWidget*> list = this->findChildren<QWidget *>();
      foreach(QWidget *w, list) {
        if(!(w->objectName() == "scrollArea" || w->objectName() == "scrollAreaWidgetContents" || w->objectName() == "qt_scrollarea_viewport" || w->objectName() == "splitter"))
            w->setEnabled(false);
      }

      QWidget* w = findChild<QWidget*>("btnAdd");
      w->setEnabled(true);
      w = findChild<QWidget*>("btnRecPrev");
      w->setEnabled(true);
      w = findChild<QWidget*>("btnRecNext");
      w->setEnabled(true);


  }
  else
  {
      // разрешаем работу со всеми элементами
      QList<QWidget*> list = this->findChildren<QWidget *>();
      foreach(QWidget *w, list) {
        w->setEnabled(true);
      }
  }
}

void UserView::updateCard(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
  if(selectionModel()->selection().indexes().count() > 0)
  {
      int selected_row = selectionModel()->selection().indexes().at(0).row();
      QSqlRelationalTableModel* m = dynamic_cast<QSqlRelationalTableModel*>(model());
      auto curRecord = m->record(selected_row);

  }
}

void UserView::reset()
{
     QLineEdit* line;

     // сбросить все поля ввода
     // колонка с firstname пользователя
     line = findChild<QLineEdit*>("edtFirstname");
     line->setText( QString("") );

     // колонка с middlename пользователя
     line = findChild<QLineEdit*>("edtMiddlename");
     line->setText( QString("") );

     // колонка с surname пользователя
     line = findChild<QLineEdit*>("edtSurname");
     line->setText( QString("") );

     // колонка  sex пользователя
     QComboBox* sex = findChild<QComboBox*>("cmbSex");
     sex->setCurrentIndex( 0 );

     // колонка  birthday пользователя
     QDateEdit* birthday = findChild<QDateEdit*>("edtBirth");
     birthday->setDate( QDate(2020,01,01) );

     // колонка personaln  пользователя
     line = findChild<QLineEdit*>("edtPersonalnum");
     line->setText( QString("") );

     // колонка  militaryn пользователя
     line = findChild<QLineEdit*>("edtMilitarynum");
     line->setText( QString("") );

     // колонка  post пользователя
     line = findChild<QLineEdit*>("edtPost");
     line->setText( QString("") );

     // колонка  flightcrew пользователя
     QCheckBox* chk = findChild<QCheckBox*>("chkFligthcrew");
     chk->setChecked( false );

     // колонка  class пользователя
     QRadioButton* rbtn = findChild<QRadioButton*>("rdbClassA");
     QButtonGroup* group = rbtn->group();
     rbtn->setChecked(true);

     // колонка  post пользователя
     QPlainTextEdit* txt = findChild<QPlainTextEdit*>("edtComment");
     txt->setPlainText( QString("") );

     // колонка  rankId пользователя
     QComboBox* cmb = findChild<QComboBox*>("cmbRank");
     cmb->setCurrentIndex( 0 );

     // колонка  groupId пользователя
     TreeComboBox* cmbG = findChild<TreeComboBox*>("cmbGroup");
     cmbG->setCurrentIndex(0);
     cmbG->setRootModelIndex(QModelIndex());

     // мы не стоим на записи. надо запретить все элементы кромке стрелок вперед, назад и новый
     QList<QWidget*> list = this->findChildren<QWidget *>();
     foreach(QWidget *w, list) {
       if(!(w->objectName() == "scrollArea" || w->objectName() == "scrollAreaWidgetContents" || w->objectName() == "qt_scrollarea_viewport" || w->objectName() == "splitter"))
           w->setEnabled(false);
     }

     QWidget* w = findChild<QWidget*>("btnAdd");
     w->setEnabled(true);
     w = findChild<QWidget*>("btnRecPrev");
     w->setEnabled(true);
     w = findChild<QWidget*>("btnRecNext");
     w->setEnabled(true);

}

void UserView::AboutToBeReset()
{
    QItemSelection selected = selectionModel()->selection();

    if(isDataChanged(selected))
    {
        QMessageBox::StandardButton reply;

        reply = QMessageBox::question(this, "Сохранить", "Сохранить изменения?",
            QMessageBox::Save | QMessageBox::Discard );

        if (reply == QMessageBox::Save) {

            SaveData(selected);
        }
    }
}

void UserView::on_btnAdd_clicked()
{
    QSqlRecord record = dynamic_cast<QSqlTableModel* >(model())->record();
    QSqlTableModel* model = dynamic_cast<QSqlTableModel* >(this->model());
    /* since the id field has the autoincrement attribute,
     * it is not necessary to indicate its value,
     * that is because this field of the request is removed.
    */
    record.remove(record.indexOf("id"));
    record.setValue(11, 1);
    record.setValue(record.indexOf("sex"), 0);
    record.setValue(record.indexOf("birthday"), QString("2020-01-01"));
    record.setValue(record.indexOf("personalN"), QString("А-000000"));
    record.setValue(record.indexOf("militaryN"), QString(""));
    record.setValue(record.indexOf("flightCrew"), 0);
    record.setValue(record.indexOf("class"), 0);
    record.setValue(record.indexOf("groupId"), 1);
    record.setValue(record.indexOf("deviceId"), 0);


    if(model->insertRecord(-1, record)){
        qDebug()<<"successful insertion";
        model->submitAll();
        model->select(); // обновляем модель, чтобы получить актуальные ID
    }
    else{
        qDebug()<<"Unsuccessful insertion";
    }

    QModelIndex upper = model->index(model->rowCount()-1, 0, QModelIndex());
    QModelIndex lower = model->index(model->rowCount()-1, 13, QModelIndex());

    selectionModel()->select(QItemSelection(upper, lower), QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
}

void UserView::on_btnDelete_clicked()
{
    QString strError;
    QSqlDatabase& db = VirtualDB().getDB();

    // Получаем модель (указатель)
    QSqlRelationalTableModel* sqlModel = dynamic_cast<QSqlRelationalTableModel*>(this->model());
    if (!sqlModel)
        return;

    QModelIndex idx = this->currentIndex();
    if (!idx.isValid())
        return;

    // Получаем ID удаляемого пользователя
    int personId = sqlModel->data(sqlModel->index(idx.row(), 0)).toInt();

    // Сбрасываем все приборы, привязанные к этому человеку
    QSqlQuery resetDevices(db);
    resetDevices.prepare("UPDATE Devices SET cuserId = 0 WHERE cuserId = ?");
    resetDevices.addBindValue(personId);
    resetDevices.exec();

    // Удаляем пользователя
    db.transaction();
    if (sqlModel->removeRows(idx.row(), 1)) {
        qDebug() << "successful deletion";
        sqlModel->submitAll();
        db.commit();
    } else {
        db.rollback();
    }

    // Обновляем модель, чтобы изменения отобразились
    sqlModel->select();

    // Выделяем первую строку (или последнюю, если удалили последнюю)
    if (sqlModel->rowCount() > 0) {
        QModelIndex upper = sqlModel->index(0, 0, QModelIndex());
        QModelIndex lower = sqlModel->index(0, 13, QModelIndex());
        selectionModel()->select(QItemSelection(upper, lower),
                                 QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
    }

    // Сообщаем, что пользователь удалён (для обновления счётчиков в дереве подразделений)
    emit userDeleted();
}

void UserView::on_btnSave_clicked()
{
    QSqlRelationalTableModel* model = dynamic_cast<QSqlRelationalTableModel* >(this->model());
    QItemSelection selected = selectionModel()->selection();

    SaveData(selected);

    // сбросить состояние, что поля ввода модифицированы
    findChild<QLineEdit*>("edtFirstname")->setModified(false);
    findChild<QLineEdit*>("edtMiddlename")->setModified(false);
    findChild<QLineEdit*>("edtSurname")->setModified(false);
    findChild<QLineEdit*>("edtPost")->setModified(false);
    findChild<QLineEdit*>("edtPersonalnum")->setModified(false);
    findChild<QLineEdit*>("edtMilitarynum")->setModified(false);
//    model->select();
}

//Изменение надписи во вкладке "Карточка", отображающей выданный прибор военнослужащему и дату выдачи
void UserView::updateDeviceInfoLabel(int personId) {
    QLabel* lbl = findChild<QLabel*>("lblDeviceinfo");
    qDebug() << "lblDeviceinfo found:" << lbl;
    if (!lbl) return;

    QSqlDatabase& mainDb = VirtualDB().getDB();
    QSqlQuery query(mainDb);
    qDebug() << ">>> updateDeviceInfoLabel person:" << personId;
    query.prepare("SELECT device_serial, issue_date FROM devices.person_device "
                  "WHERE person_id = ? AND return_date IS NULL ORDER BY issue_date DESC LIMIT 1");
    query.addBindValue(personId);
    if (query.exec() && query.next()) {
        QString serial = query.value(0).toString();
        QDateTime issueData = query.value(1).toDateTime();
        lbl -> setText(tr("Прибор %1 (выдан %2)")
                       .arg(serial)
                       .arg(issueData.toString("dd.MM.yyyy")));
    } else {
        lbl -> setText("Прибор не назначен");
    }
}

void UserView::on_btnReissueDevice_clicked()
{
    QModelIndex idx = currentIndex();
    if (!idx.isValid()) {
        QMessageBox::information(this, tr("Информация"), tr("Не выбран военнослужащий"));
        return;
    }

    int personId = model()->data(idx.sibling(idx.row(), 0)).toInt();

    qDebug() << "--- Перезапись прибора ---";
    qDebug() << "Текущий индекс строки:" << idx.row();
    qDebug() << "Полученный personId:" << personId;
    qDebug() << "ФИО из модели (столбцы 1,2,3):"
             << model()->data(idx.sibling(idx.row(), 1)).toString()
             << model()->data(idx.sibling(idx.row(), 2)).toString()
             << model()->data(idx.sibling(idx.row(), 3)).toString();

    // Получить текущий серийный номер (если есть) через ОСНОВНОЕ соединение
    QString currentSerial;
    QSqlDatabase& mainDb = VirtualDB().getDB();
    QSqlQuery query(mainDb);
    query.prepare("SELECT device_serial FROM devices.person_device "
                  "WHERE person_id = ? AND return_date IS NULL");
    query.addBindValue(personId);
    if (query.exec() && query.next()) {
        currentSerial = query.value(0).toString();
        qDebug() << "Старый серийный номер:" << currentSerial;
    }

    // Диалог перезаписи
    QDialog dlg(this);
    dlg.setWindowTitle(tr("Перезапись дозиметра"));
    QFormLayout layout(&dlg);

    QLineEdit edtOldSerial;
    edtOldSerial.setText(currentSerial);
    edtOldSerial.setReadOnly(true);
    layout.addRow(tr("Текущий серийный номер:"), &edtOldSerial);

    QLineEdit edtNewSerial;
    layout.addRow(tr("Новый серийный номер:"), &edtNewSerial);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
                               Qt::Horizontal, &dlg);
    layout.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() == QDialog::Accepted) {
        QString newSerial = edtNewSerial.text().trimmed();
        if (newSerial.isEmpty()) {
            QMessageBox::warning(this, tr("Ошибка"), tr("Введите новый серийный номер"));
            return;
        }

        // Подтверждение
        QMessageBox::StandardButton reply = QMessageBox::question(
            this, tr("Подтверждение"),
            tr("Вы уверены, что хотите заменить прибор?\nТекущий: %1\nНовый: %2")
                .arg(currentSerial.isEmpty() ? tr("отсутствует") : currentSerial)
                .arg(newSerial),
            QMessageBox::Yes | QMessageBox::No);
        if (reply != QMessageBox::Yes)
            return;

        // Все изменения в devices.person_device делаем через основное соединение
        mainDb.transaction();

        // 1. Пометить старый прибор как возвращённый (если был)
        if (!currentSerial.isEmpty()) {
            QSqlQuery updateOld(mainDb);
            updateOld.prepare("UPDATE devices.person_device SET return_date = datetime('now', 'localtime') "
                              "WHERE person_id = ? AND device_serial = ? AND return_date IS NULL");
            updateOld.addBindValue(personId);
            updateOld.addBindValue(currentSerial);
            if (!updateOld.exec()) {
                mainDb.rollback();
                QMessageBox::critical(this, tr("Ошибка"), updateOld.lastError().text());
                return;
            }
        }

        // 2. Выдать новый прибор
        QSqlQuery insertNew(mainDb);
        insertNew.prepare("INSERT INTO devices.person_device "
                          "(person_id, device_serial, issue_date) "
                          "VALUES (?, ?, datetime('now', 'localtime'))");
        insertNew.addBindValue(personId);
        insertNew.addBindValue(newSerial);
        if (!insertNew.exec()) {
            mainDb.rollback();
            QMessageBox::critical(this, tr("Ошибка"), insertNew.lastError().text());
            return;
        }

        mainDb.commit();

        // Синхронизируем основную таблицу Devices
        qDebug() << "Вызываю syncDeviceToMainDb для нового прибора: serial=" << newSerial << " personId=" << personId;
        //syncDeviceToMainDb(newSerial, personId);
        //if (!currentSerial.isEmpty()) {
        //    syncDeviceToMainDb(currentSerial, 0);  // старый прибор больше не у владельца
        //}

        // Сначала сбрасываем все приборы, которые сейчас числятся за этим человеком
        QSqlQuery resetOwner(mainDb);
        resetOwner.prepare("UPDATE Devices SET cuserId = 0 WHERE cuserId = ?");
        resetOwner.addBindValue(personId);
        resetOwner.exec();

        // Назначаем новый прибор
        syncDeviceToMainDb(newSerial, personId);

        // Старый прибор больше не привязан (уже сброшен предыдущим запросом)
        // Но для надёжности можно оставить этот вызов, он не помешает
        if (!currentSerial.isEmpty()) {
            syncDeviceToMainDb(currentSerial, 0);
        }

        updateDeviceInfoLabel(personId);
        QMessageBox::information(this, tr("Успех"), tr("Прибор успешно перезаписан"));
    }
}

// Связь таблиц "Приборы" и "История приборов"
void UserView::syncDeviceToMainDb(const QString& serial, int personId) {
    QSqlDatabase& mainDb = VirtualDB().getDB();
    QSqlQuery query(mainDb);
    // Проверяем, существует ли такой серийный номер
    query.prepare("SELECT id FROM Devices WHERE serial_number = ?");
    query.addBindValue(serial);
    if (query.exec() && query.next()) {
        // Обновляем владельца
        QSqlQuery update(mainDb);
        update.prepare("UPDATE Devices SET cuserId = ? WHERE serial_number = ?");
        update.addBindValue(personId);
        update.addBindValue(serial);
        update.exec();
    } else {
        // Вставляем новый прибор (тип по умолчанию 0)
        QSqlQuery insert(mainDb);
        insert.prepare("INSERT INTO Devices (serial_number, typeId, cuserId) VALUES (?, 0, ?)");
        insert.addBindValue(serial);
        insert.addBindValue(personId);
        insert.exec();
    }
    emit deviceChanged();
}
