#include <QApplication>
#include <QTimer>
#include "mainwindow.h"

// Ancient Casino — Qt C++ college demo project
// Games: Farkle (first to 3,000 pts) and Shut the Box (lowest tile sum)
// Admin login: username ADMIN, password casino123

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("AncientCasino");
    app.setOrganizationName("CollegeDemo");

    // Old-world casino theme: dark charcoal + muted parchment
    const QString style = R"(
        * { font-family: Georgia, "Times New Roman", serif; }

        QWidget {
            background-color: #1c1a17;
            color: #cfc2a0;
            font-size: 13px;
        }
        QMainWindow { background-color: #1c1a17; }

        QPushButton {
            background-color: #2e2a22;
            color: #cfc2a0;
            border: 1px solid #5a5040;
            border-radius: 4px;
            padding: 6px 14px;
            min-height: 24px;
        }
        QPushButton:hover    { background-color: #3e3830; }
        QPushButton:pressed  { background-color: #4e4838; }
        QPushButton:disabled { background-color: #222018; color: #5a5040; border-color: #333020; }

        QLineEdit {
            background-color: #252320;
            color: #cfc2a0;
            border: 1px solid #5a5040;
            border-radius: 3px;
            padding: 4px 8px;
            selection-background-color: #5a5040;
        }
        QLabel { color: #cfc2a0; background: transparent; }

        QGroupBox {
            border: 1px solid #464035;
            border-radius: 5px;
            margin-top: 12px;
            padding-top: 8px;
            color: #cfc2a0;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top center;
            padding: 0 6px;
            color: #cfc2a0;
        }

        QComboBox {
            background-color: #252320;
            color: #cfc2a0;
            border: 1px solid #5a5040;
            border-radius: 3px;
            padding: 4px 8px;
        }
        QComboBox::drop-down { border: none; }
        QComboBox QAbstractItemView {
            background-color: #252320;
            color: #cfc2a0;
            selection-background-color: #3e3830;
        }

        QSpinBox {
            background-color: #252320;
            color: #cfc2a0;
            border: 1px solid #5a5040;
            border-radius: 3px;
            padding: 4px;
        }
        QSpinBox::up-button, QSpinBox::down-button {
            background-color: #2e2a22;
            border: 1px solid #5a5040;
        }

        QTabWidget::pane   { border: 1px solid #464035; }
        QTabBar::tab       { background-color: #222018; color: #8a8070;
                             border: 1px solid #464035; padding: 6px 14px; }
        QTabBar::tab:selected { background-color: #2e2a22; color: #cfc2a0; }
        QTabBar::tab:hover    { background-color: #2a2620; }

        QTableWidget {
            background-color: #1e1c18;
            color: #cfc2a0;
            gridline-color: #333028;
            border: 1px solid #464035;
        }
        QHeaderView::section {
            background-color: #2e2a22;
            color: #cfc2a0;
            border: 1px solid #464035;
            padding: 5px;
            font-weight: bold;
        }
        QTableWidget::item:selected { background-color: #3e3830; }

        QScrollBar:vertical {
            background-color: #222018;
            width: 10px;
        }
        QScrollBar::handle:vertical { background-color: #464035; border-radius: 4px; }

        QCheckBox { color: #cfc2a0; spacing: 6px; }
        QCheckBox::indicator {
            width: 16px; height: 16px;
            border: 1px solid #5a5040;
            background-color: #252320;
            border-radius: 3px;
        }
        QCheckBox::indicator:checked { background-color: #5a5040; }

        QMessageBox       { background-color: #1c1a17; }
        QMessageBox QLabel { color: #cfc2a0; }
        QMessageBox QPushButton { min-width: 80px; }

        QDialog { background-color: #1c1a17; }

        QStatusBar { background-color: #161410; color: #5a5040; font-size: 11px; }
        QSplitter::handle { background-color: #3a3528; }
    )";

    app.setStyleSheet(style);

    MainWindow w;
    w.resize(950, 650);
    w.show();
    return app.exec();
}
