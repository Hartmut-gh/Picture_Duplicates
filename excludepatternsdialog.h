
#ifndef EXCLUDEPATTERNSDIALOG_H
#define EXCLUDEPATTERNSDIALOG_H

#include <QDialog>
#include <QStringList>

class QListWidget;
class QWidget;

class ExcludePatternsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ExcludePatternsDialog(
        const QStringList &excludePatterns,
        QWidget *parent = nullptr);

    // true  = OK wurde gedrückt
    // false = Abbrechen
    //
    // changed wird nur bei OK true, wenn sich
    // die Liste tatsächlich geändert hat.

    static bool editPatterns(
        QStringList &excludePatterns,
        bool *changed,
        QWidget *parent = nullptr);

    QStringList result() const;

private slots:
    void addPattern();
    void removePattern();
    void modifyPattern();

private:
    QListWidget *m_listWidget;
    QStringList m_originalPatterns;

    QPushButton *addButton;
    QPushButton *removeButton;
    QPushButton *modifyButton;

    static QString displayPattern(const QString &pattern);
};

#endif // EXCLUDEPATTERNSDIALOG_H
