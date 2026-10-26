#include "excludepatternsdialog.h"

#include <QListWidget>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QInputDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QAbstractItemView>
#include <QMessageBox>


ExcludePatternsDialog::ExcludePatternsDialog(
    const QStringList &excludePatterns,
    QWidget *parent)
    : QDialog(parent),
    m_listWidget(new QListWidget(this)),
    m_originalPatterns(excludePatterns)
{
    setWindowTitle(qtTrId("excludepatternsdialog.title"));
    setModal(true);
    resize(500, 350);

    for (const QString &pattern : excludePatterns) {
        auto *item = new QListWidgetItem(displayPattern(pattern));
        item->setData(Qt::UserRole, pattern);
        m_listWidget->addItem(item);
    }

    m_listWidget->setSelectionMode(
        QAbstractItemView::SingleSelection);

    auto *helpLabel = new QLabel(qtTrId("excludepatternsdialog.help"), this);
    helpLabel->setWordWrap(true);

    addButton    = new QPushButton(qtTrId("excludepatternsdialog.button.add"), this);
    removeButton = new QPushButton(qtTrId("excludepatternsdialog.button.remove"), this); removeButton->setEnabled(excludePatterns.count() > 0);
    modifyButton = new QPushButton(qtTrId("excludepatternsdialog.button.modify"), this); modifyButton->setEnabled(excludePatterns.count() > 0);

    auto *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok |
        QDialogButtonBox::Cancel,
        this);

    auto *actionLayout = new QHBoxLayout;
    actionLayout->addWidget(addButton);
    actionLayout->addWidget(removeButton);
    actionLayout->addWidget(modifyButton);
    actionLayout->addStretch();

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_listWidget);
    mainLayout->addWidget(helpLabel);  // help text
    mainLayout->addLayout(actionLayout);
    mainLayout->addWidget(buttonBox);

    connect(addButton, &QPushButton::clicked,
            this, &ExcludePatternsDialog::addPattern);

    connect(removeButton, &QPushButton::clicked,
            this, &ExcludePatternsDialog::removePattern);

    connect(modifyButton, &QPushButton::clicked,
            this, &ExcludePatternsDialog::modifyPattern);

    connect(buttonBox, &QDialogButtonBox::accepted,
            this, &QDialog::accept);

    connect(buttonBox, &QDialogButtonBox::rejected,
            this, &QDialog::reject);
}

// -------------------------------------------------------------------------------------------------------------
void ExcludePatternsDialog::addPattern()
{
    bool ok = false;

    const QString pattern = QInputDialog::getText(
        this,
        qtTrId("excludepatternsdialog.dialog.add.title"),
        qtTrId("excludepatternsdialog.dialog.add.prompt"),
        QLineEdit::Normal,
        QString(),
        &ok);

    if (!ok || pattern.trimmed().isEmpty())
        return;

    if (ok) {
        auto *item = new QListWidgetItem(displayPattern(pattern));
        item->setData(Qt::UserRole, pattern);
        m_listWidget->addItem(item);
        m_listWidget->setCurrentItem(item);

        removeButton->setEnabled(true);
        modifyButton->setEnabled(true);
    }

}

// -------------------------------------------------------------------------------------------------------------
void ExcludePatternsDialog::removePattern()
{
    const int row = m_listWidget->currentRow();

    if (row < 0)
        return;

    const QString pattern = m_listWidget->item(row)->data(Qt::UserRole).toString();

    const auto answer = QMessageBox::question(
        this,
        qtTrId("excludepatternsdialog.dialog.remove.title"),
        qtTrId("excludepatternsdialog.dialog.remove.prompt").arg(pattern),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (answer != QMessageBox::Yes)
        return;

    delete m_listWidget->takeItem(row);

    if (m_listWidget->count() == 0)
    {
        removeButton->setEnabled(false);
        modifyButton->setEnabled(false);
    }
}

// -------------------------------------------------------------------------------------------------------------
void ExcludePatternsDialog::modifyPattern()
{
    const int row = m_listWidget->currentRow();

    if (row < 0)
        return;

    QListWidgetItem *item = m_listWidget->item(row);

    bool ok = false;

    const QString pattern = QInputDialog::getText(
        this,
        qtTrId("excludepatternsdialog.dialog.modify.title"),
        qtTrId("excludepatternsdialog.dialog.modify.prompt"),
        QLineEdit::Normal,
        item->data(Qt::UserRole).toString(),
        &ok);

    if (!ok || pattern.trimmed().isEmpty())
        return;

    if (ok)
    {
        item->setData(Qt::UserRole, pattern);
        item->setText(displayPattern(pattern));
    }
}

// -------------------------------------------------------------------------------------------------------------
QStringList ExcludePatternsDialog::result() const
{
    QStringList patterns;

    for (int i = 0; i < m_listWidget->count(); ++i)
        patterns.append(m_listWidget->item(i)->data(Qt::UserRole).toString());

    return patterns;
}

// -------------------------------------------------------------------------------------------------------------
bool ExcludePatternsDialog::editPatterns(
    QStringList &excludePatterns,
    bool *changed,
    QWidget *parent)
{
    if (changed)
        *changed = false;

    ExcludePatternsDialog dialog(excludePatterns, parent);

    if (dialog.exec() != QDialog::Accepted)
        return false;

    const QStringList newPatterns = dialog.result();

    const bool hasChanged = (newPatterns != excludePatterns);

    excludePatterns = newPatterns;

    if (changed)
        *changed = hasChanged;

    return true;
}


// -------------------------------------------------------------------------------------------------------------
QString ExcludePatternsDialog::displayPattern(const QString &pattern)
{
    QString result = pattern;

    // Führende Leerzeichen und Tabs markieren
    int i = 0;
    while (i < result.size() &&
           (result[i] == QChar(' ') || result[i] == QChar('\t')))
    {
        result[i] = (result[i] == QChar('\t'))
        ? QChar(0x2192)  // →
        : QChar(0x00B7); // ·
        ++i;
    }

    // Nachfolgende Leerzeichen und Tabs markieren
    i = result.size() - 1;
    while (i >= 0 &&
           (result[i] == QChar(' ') || result[i] == QChar('\t')))
    {
        result[i] = (result[i] == QChar('\t'))
        ? QChar(0x2192)  // →
        : QChar(0x00B7); // ·
        --i;
    }

    return result;
}

// -------------------------------------------------------------------------------------------------------------

// -------------------------------------------------------------------------------------------------------------
