#ifndef MEDIADETAILDIALOG_H
#define MEDIADETAILDIALOG_H

#include <QDialog>

class QLabel;
class QPushButton;
class Media;

class MediaDetailDialog : public QDialog
{
    Q_OBJECT
public:
    explicit MediaDetailDialog(Media* media, QWidget *parent = nullptr);
    ~MediaDetailDialog();

private:
    QLabel* m_photoLabel;
    QLabel* m_descriptionLabel;
    QPushButton* m_closeButton;
};

#endif // MEDIADETAILDIALOG_H
