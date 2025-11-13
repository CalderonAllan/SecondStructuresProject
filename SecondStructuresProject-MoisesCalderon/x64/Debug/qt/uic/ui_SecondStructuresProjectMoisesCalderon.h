/********************************************************************************
** Form generated from reading UI file 'SecondStructuresProjectMoisesCalderon.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SECONDSTRUCTURESPROJECTMOISESCALDERON_H
#define UI_SECONDSTRUCTURESPROJECTMOISESCALDERON_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SecondStructuresProjectMoisesCalderonClass
{
public:
    QWidget *centralWidget;
    QHBoxLayout *horizontalLayout;
    QSplitter *splitter;
    QScrollArea *verticalView;
    QWidget *verticalViewContents;
    QVBoxLayout *verticalLayout_verticalView;
    QLabel *label;
    QWidget *rightPanel;
    QVBoxLayout *verticalLayout_right;
    QTabWidget *tabWidget;
    QWidget *tabStations;
    QVBoxLayout *verticalLayout_tab1;
    QGroupBox *groupAddStation;
    QVBoxLayout *verticalLayout_addStation;
    QGridLayout *gridLayout_addStation;
    QLabel *labelStationId;
    QLineEdit *txtStationId;
    QLabel *labelStationName;
    QLineEdit *txtStationName;
    QHBoxLayout *horizontalLayout_addStationButtons;
    QPushButton *btnAddStation;
    QSpacerItem *horizontalSpacer_addStation;
    QPushButton *btnDeleteStation;
    QPushButton *btnSearchStation;
    QGroupBox *groupStations;
    QVBoxLayout *verticalLayout_stations;
    QTableWidget *tblStations;
    QGroupBox *groupAddConnection;
    QVBoxLayout *verticalLayout_addConnection;
    QGridLayout *gridLayout_addConnection;
    QLabel *labelOrigin;
    QComboBox *cbOrigin;
    QLabel *labelDestination;
    QComboBox *cbDestination;
    QLabel *labelTime;
    QComboBox *cbTime;
    QHBoxLayout *horizontalLayout_addConnectionButtons;
    QPushButton *btnAddConnection;
    QSpacerItem *horizontalSpacer_addConnection;
    QPushButton *btnDeleteConnection;
    QPushButton *btnSearchConnection;
    QGroupBox *groupConnections;
    QVBoxLayout *verticalLayout_connections;
    QTableWidget *tblConnections;
    QSpacerItem *verticalSpacer_tab1;
    QWidget *tabAlgorithms;
    QVBoxLayout *verticalLayout_algorithms;
    QGroupBox *groupAlgorithmSelection;
    QGridLayout *gridLayout_algorithms;
    QLabel *lblAlgorithm;
    QComboBox *comboAlgorithmSelection;
    QPushButton *btnRunAlgorithm;
    QLabel *lblAlgSource;
    QComboBox *comboAlgSource;
    QLabel *lblAlgTarget;
    QComboBox *comboAlgTarget;
    QPushButton *btnClean;
    QGroupBox *groupAlgorithmOutput;
    QVBoxLayout *verticalLayout_algOut;
    QTextEdit *txtAlgorithmOutput;
    QWidget *tabClosuresIncidents;
    QVBoxLayout *verticalLayout_Closures;
    QGroupBox *groupBoxClosures;
    QGridLayout *gridLayoutClosures;
    QPushButton *btnSaveClosures;
    QPushButton *btnOpenSelected;
    QPushButton *btnLoadClosures;
    QPushButton *btnCloseSelected;
    QTableWidget *tblCIConnections;
    QGroupBox *groupBoxIncidents;
    QGridLayout *gridLayoutIncidents;
    QLabel *lblIncidentMode;
    QComboBox *cbIncidentMode;
    QLabel *lblIncidentValue;
    QDoubleSpinBox *sbIncidentValue;
    QPushButton *btnApplyIncident;
    QPushButton *btnClearIncident;
    QLabel *lblIncidentNote;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *SecondStructuresProjectMoisesCalderonClass)
    {
        if (SecondStructuresProjectMoisesCalderonClass->objectName().isEmpty())
            SecondStructuresProjectMoisesCalderonClass->setObjectName("SecondStructuresProjectMoisesCalderonClass");
        SecondStructuresProjectMoisesCalderonClass->resize(995, 652);
        centralWidget = new QWidget(SecondStructuresProjectMoisesCalderonClass);
        centralWidget->setObjectName("centralWidget");
        horizontalLayout = new QHBoxLayout(centralWidget);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName("horizontalLayout");
        splitter = new QSplitter(centralWidget);
        splitter->setObjectName("splitter");
        splitter->setOrientation(Qt::Orientation::Horizontal);
        verticalView = new QScrollArea(splitter);
        verticalView->setObjectName("verticalView");
        verticalView->setWidgetResizable(true);
        verticalViewContents = new QWidget();
        verticalViewContents->setObjectName("verticalViewContents");
        verticalViewContents->setGeometry(QRect(0, 0, 1496, 638));
        verticalLayout_verticalView = new QVBoxLayout(verticalViewContents);
        verticalLayout_verticalView->setSpacing(8);
        verticalLayout_verticalView->setContentsMargins(11, 11, 11, 11);
        verticalLayout_verticalView->setObjectName("verticalLayout_verticalView");
        verticalLayout_verticalView->setContentsMargins(12, 12, 12, 12);
        label = new QLabel(verticalViewContents);
        label->setObjectName("label");
        label->setPixmap(QPixmap(QString::fromUtf8(":/SecondStructuresProjectMoisesCalderon/Screenshot 2025-10-19 203948.png")));

        verticalLayout_verticalView->addWidget(label);

        verticalView->setWidget(verticalViewContents);
        splitter->addWidget(verticalView);
        rightPanel = new QWidget(splitter);
        rightPanel->setObjectName("rightPanel");
        verticalLayout_right = new QVBoxLayout(rightPanel);
        verticalLayout_right->setSpacing(6);
        verticalLayout_right->setContentsMargins(11, 11, 11, 11);
        verticalLayout_right->setObjectName("verticalLayout_right");
        verticalLayout_right->setContentsMargins(8, 8, 8, 8);
        tabWidget = new QTabWidget(rightPanel);
        tabWidget->setObjectName("tabWidget");
        tabStations = new QWidget();
        tabStations->setObjectName("tabStations");
        verticalLayout_tab1 = new QVBoxLayout(tabStations);
        verticalLayout_tab1->setSpacing(6);
        verticalLayout_tab1->setContentsMargins(11, 11, 11, 11);
        verticalLayout_tab1->setObjectName("verticalLayout_tab1");
        groupAddStation = new QGroupBox(tabStations);
        groupAddStation->setObjectName("groupAddStation");
        verticalLayout_addStation = new QVBoxLayout(groupAddStation);
        verticalLayout_addStation->setSpacing(6);
        verticalLayout_addStation->setContentsMargins(11, 11, 11, 11);
        verticalLayout_addStation->setObjectName("verticalLayout_addStation");
        gridLayout_addStation = new QGridLayout();
        gridLayout_addStation->setSpacing(6);
        gridLayout_addStation->setObjectName("gridLayout_addStation");
        labelStationId = new QLabel(groupAddStation);
        labelStationId->setObjectName("labelStationId");

        gridLayout_addStation->addWidget(labelStationId, 0, 0, 1, 1);

        txtStationId = new QLineEdit(groupAddStation);
        txtStationId->setObjectName("txtStationId");

        gridLayout_addStation->addWidget(txtStationId, 0, 1, 1, 1);

        labelStationName = new QLabel(groupAddStation);
        labelStationName->setObjectName("labelStationName");

        gridLayout_addStation->addWidget(labelStationName, 0, 2, 1, 1);

        txtStationName = new QLineEdit(groupAddStation);
        txtStationName->setObjectName("txtStationName");

        gridLayout_addStation->addWidget(txtStationName, 0, 3, 1, 1);


        verticalLayout_addStation->addLayout(gridLayout_addStation);

        horizontalLayout_addStationButtons = new QHBoxLayout();
        horizontalLayout_addStationButtons->setSpacing(6);
        horizontalLayout_addStationButtons->setObjectName("horizontalLayout_addStationButtons");
        btnAddStation = new QPushButton(groupAddStation);
        btnAddStation->setObjectName("btnAddStation");

        horizontalLayout_addStationButtons->addWidget(btnAddStation);

        horizontalSpacer_addStation = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_addStationButtons->addItem(horizontalSpacer_addStation);

        btnDeleteStation = new QPushButton(groupAddStation);
        btnDeleteStation->setObjectName("btnDeleteStation");

        horizontalLayout_addStationButtons->addWidget(btnDeleteStation);

        btnSearchStation = new QPushButton(groupAddStation);
        btnSearchStation->setObjectName("btnSearchStation");

        horizontalLayout_addStationButtons->addWidget(btnSearchStation);


        verticalLayout_addStation->addLayout(horizontalLayout_addStationButtons);


        verticalLayout_tab1->addWidget(groupAddStation);

        groupStations = new QGroupBox(tabStations);
        groupStations->setObjectName("groupStations");
        verticalLayout_stations = new QVBoxLayout(groupStations);
        verticalLayout_stations->setSpacing(6);
        verticalLayout_stations->setContentsMargins(11, 11, 11, 11);
        verticalLayout_stations->setObjectName("verticalLayout_stations");
        tblStations = new QTableWidget(groupStations);
        if (tblStations->columnCount() < 2)
            tblStations->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tblStations->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tblStations->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        tblStations->setObjectName("tblStations");
        tblStations->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        tblStations->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tblStations->setColumnCount(2);

        verticalLayout_stations->addWidget(tblStations);


        verticalLayout_tab1->addWidget(groupStations);

        groupAddConnection = new QGroupBox(tabStations);
        groupAddConnection->setObjectName("groupAddConnection");
        verticalLayout_addConnection = new QVBoxLayout(groupAddConnection);
        verticalLayout_addConnection->setSpacing(6);
        verticalLayout_addConnection->setContentsMargins(11, 11, 11, 11);
        verticalLayout_addConnection->setObjectName("verticalLayout_addConnection");
        gridLayout_addConnection = new QGridLayout();
        gridLayout_addConnection->setSpacing(6);
        gridLayout_addConnection->setObjectName("gridLayout_addConnection");
        labelOrigin = new QLabel(groupAddConnection);
        labelOrigin->setObjectName("labelOrigin");

        gridLayout_addConnection->addWidget(labelOrigin, 0, 0, 1, 1);

        cbOrigin = new QComboBox(groupAddConnection);
        cbOrigin->setObjectName("cbOrigin");

        gridLayout_addConnection->addWidget(cbOrigin, 0, 1, 1, 1);

        labelDestination = new QLabel(groupAddConnection);
        labelDestination->setObjectName("labelDestination");

        gridLayout_addConnection->addWidget(labelDestination, 0, 2, 1, 1);

        cbDestination = new QComboBox(groupAddConnection);
        cbDestination->setObjectName("cbDestination");

        gridLayout_addConnection->addWidget(cbDestination, 0, 3, 1, 1);

        labelTime = new QLabel(groupAddConnection);
        labelTime->setObjectName("labelTime");

        gridLayout_addConnection->addWidget(labelTime, 0, 4, 1, 1);

        cbTime = new QComboBox(groupAddConnection);
        cbTime->addItem(QString());
        cbTime->addItem(QString());
        cbTime->addItem(QString());
        cbTime->addItem(QString());
        cbTime->addItem(QString());
        cbTime->addItem(QString());
        cbTime->addItem(QString());
        cbTime->addItem(QString());
        cbTime->addItem(QString());
        cbTime->setObjectName("cbTime");

        gridLayout_addConnection->addWidget(cbTime, 0, 5, 1, 1);


        verticalLayout_addConnection->addLayout(gridLayout_addConnection);

        horizontalLayout_addConnectionButtons = new QHBoxLayout();
        horizontalLayout_addConnectionButtons->setSpacing(6);
        horizontalLayout_addConnectionButtons->setObjectName("horizontalLayout_addConnectionButtons");
        btnAddConnection = new QPushButton(groupAddConnection);
        btnAddConnection->setObjectName("btnAddConnection");

        horizontalLayout_addConnectionButtons->addWidget(btnAddConnection);

        horizontalSpacer_addConnection = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_addConnectionButtons->addItem(horizontalSpacer_addConnection);

        btnDeleteConnection = new QPushButton(groupAddConnection);
        btnDeleteConnection->setObjectName("btnDeleteConnection");

        horizontalLayout_addConnectionButtons->addWidget(btnDeleteConnection);

        btnSearchConnection = new QPushButton(groupAddConnection);
        btnSearchConnection->setObjectName("btnSearchConnection");

        horizontalLayout_addConnectionButtons->addWidget(btnSearchConnection);


        verticalLayout_addConnection->addLayout(horizontalLayout_addConnectionButtons);


        verticalLayout_tab1->addWidget(groupAddConnection);

        groupConnections = new QGroupBox(tabStations);
        groupConnections->setObjectName("groupConnections");
        verticalLayout_connections = new QVBoxLayout(groupConnections);
        verticalLayout_connections->setSpacing(6);
        verticalLayout_connections->setContentsMargins(11, 11, 11, 11);
        verticalLayout_connections->setObjectName("verticalLayout_connections");
        tblConnections = new QTableWidget(groupConnections);
        if (tblConnections->columnCount() < 3)
            tblConnections->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tblConnections->setHorizontalHeaderItem(0, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tblConnections->setHorizontalHeaderItem(1, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tblConnections->setHorizontalHeaderItem(2, __qtablewidgetitem4);
        tblConnections->setObjectName("tblConnections");
        tblConnections->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        tblConnections->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tblConnections->setColumnCount(3);

        verticalLayout_connections->addWidget(tblConnections);


        verticalLayout_tab1->addWidget(groupConnections);

        verticalSpacer_tab1 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_tab1->addItem(verticalSpacer_tab1);

        tabWidget->addTab(tabStations, QString());
        tabAlgorithms = new QWidget();
        tabAlgorithms->setObjectName("tabAlgorithms");
        verticalLayout_algorithms = new QVBoxLayout(tabAlgorithms);
        verticalLayout_algorithms->setSpacing(6);
        verticalLayout_algorithms->setContentsMargins(11, 11, 11, 11);
        verticalLayout_algorithms->setObjectName("verticalLayout_algorithms");
        groupAlgorithmSelection = new QGroupBox(tabAlgorithms);
        groupAlgorithmSelection->setObjectName("groupAlgorithmSelection");
        gridLayout_algorithms = new QGridLayout(groupAlgorithmSelection);
        gridLayout_algorithms->setSpacing(6);
        gridLayout_algorithms->setContentsMargins(11, 11, 11, 11);
        gridLayout_algorithms->setObjectName("gridLayout_algorithms");
        lblAlgorithm = new QLabel(groupAlgorithmSelection);
        lblAlgorithm->setObjectName("lblAlgorithm");

        gridLayout_algorithms->addWidget(lblAlgorithm, 0, 0, 1, 1);

        comboAlgorithmSelection = new QComboBox(groupAlgorithmSelection);
        comboAlgorithmSelection->addItem(QString());
        comboAlgorithmSelection->addItem(QString());
        comboAlgorithmSelection->addItem(QString());
        comboAlgorithmSelection->addItem(QString());
        comboAlgorithmSelection->addItem(QString());
        comboAlgorithmSelection->addItem(QString());
        comboAlgorithmSelection->setObjectName("comboAlgorithmSelection");

        gridLayout_algorithms->addWidget(comboAlgorithmSelection, 0, 1, 1, 1);

        btnRunAlgorithm = new QPushButton(groupAlgorithmSelection);
        btnRunAlgorithm->setObjectName("btnRunAlgorithm");

        gridLayout_algorithms->addWidget(btnRunAlgorithm, 0, 2, 1, 1);

        lblAlgSource = new QLabel(groupAlgorithmSelection);
        lblAlgSource->setObjectName("lblAlgSource");

        gridLayout_algorithms->addWidget(lblAlgSource, 1, 0, 1, 1);

        comboAlgSource = new QComboBox(groupAlgorithmSelection);
        comboAlgSource->setObjectName("comboAlgSource");

        gridLayout_algorithms->addWidget(comboAlgSource, 1, 1, 1, 1);

        lblAlgTarget = new QLabel(groupAlgorithmSelection);
        lblAlgTarget->setObjectName("lblAlgTarget");

        gridLayout_algorithms->addWidget(lblAlgTarget, 2, 0, 1, 1);

        comboAlgTarget = new QComboBox(groupAlgorithmSelection);
        comboAlgTarget->setObjectName("comboAlgTarget");

        gridLayout_algorithms->addWidget(comboAlgTarget, 2, 1, 1, 1);

        btnClean = new QPushButton(groupAlgorithmSelection);
        btnClean->setObjectName("btnClean");

        gridLayout_algorithms->addWidget(btnClean, 1, 2, 1, 1);


        verticalLayout_algorithms->addWidget(groupAlgorithmSelection);

        groupAlgorithmOutput = new QGroupBox(tabAlgorithms);
        groupAlgorithmOutput->setObjectName("groupAlgorithmOutput");
        verticalLayout_algOut = new QVBoxLayout(groupAlgorithmOutput);
        verticalLayout_algOut->setSpacing(6);
        verticalLayout_algOut->setContentsMargins(11, 11, 11, 11);
        verticalLayout_algOut->setObjectName("verticalLayout_algOut");
        txtAlgorithmOutput = new QTextEdit(groupAlgorithmOutput);
        txtAlgorithmOutput->setObjectName("txtAlgorithmOutput");
        txtAlgorithmOutput->setReadOnly(true);

        verticalLayout_algOut->addWidget(txtAlgorithmOutput);


        verticalLayout_algorithms->addWidget(groupAlgorithmOutput);

        tabWidget->addTab(tabAlgorithms, QString());
        tabClosuresIncidents = new QWidget();
        tabClosuresIncidents->setObjectName("tabClosuresIncidents");
        verticalLayout_Closures = new QVBoxLayout(tabClosuresIncidents);
        verticalLayout_Closures->setSpacing(8);
        verticalLayout_Closures->setContentsMargins(9, 9, 9, 9);
        verticalLayout_Closures->setObjectName("verticalLayout_Closures");
        groupBoxClosures = new QGroupBox(tabClosuresIncidents);
        groupBoxClosures->setObjectName("groupBoxClosures");
        gridLayoutClosures = new QGridLayout(groupBoxClosures);
        gridLayoutClosures->setSpacing(6);
        gridLayoutClosures->setContentsMargins(11, 11, 11, 11);
        gridLayoutClosures->setObjectName("gridLayoutClosures");
        btnSaveClosures = new QPushButton(groupBoxClosures);
        btnSaveClosures->setObjectName("btnSaveClosures");

        gridLayoutClosures->addWidget(btnSaveClosures, 0, 1, 1, 1);

        btnOpenSelected = new QPushButton(groupBoxClosures);
        btnOpenSelected->setObjectName("btnOpenSelected");

        gridLayoutClosures->addWidget(btnOpenSelected, 0, 3, 1, 1);

        btnLoadClosures = new QPushButton(groupBoxClosures);
        btnLoadClosures->setObjectName("btnLoadClosures");

        gridLayoutClosures->addWidget(btnLoadClosures, 0, 0, 1, 1);

        btnCloseSelected = new QPushButton(groupBoxClosures);
        btnCloseSelected->setObjectName("btnCloseSelected");

        gridLayoutClosures->addWidget(btnCloseSelected, 0, 2, 1, 1);

        tblCIConnections = new QTableWidget(groupBoxClosures);
        if (tblCIConnections->columnCount() < 5)
            tblCIConnections->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tblCIConnections->setHorizontalHeaderItem(0, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tblCIConnections->setHorizontalHeaderItem(1, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tblCIConnections->setHorizontalHeaderItem(2, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        tblCIConnections->setHorizontalHeaderItem(3, __qtablewidgetitem8);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        tblCIConnections->setHorizontalHeaderItem(4, __qtablewidgetitem9);
        tblCIConnections->setObjectName("tblCIConnections");
        tblCIConnections->setRowCount(0);
        tblCIConnections->setColumnCount(5);

        gridLayoutClosures->addWidget(tblCIConnections, 1, 0, 1, 4);


        verticalLayout_Closures->addWidget(groupBoxClosures);

        groupBoxIncidents = new QGroupBox(tabClosuresIncidents);
        groupBoxIncidents->setObjectName("groupBoxIncidents");
        gridLayoutIncidents = new QGridLayout(groupBoxIncidents);
        gridLayoutIncidents->setSpacing(6);
        gridLayoutIncidents->setContentsMargins(11, 11, 11, 11);
        gridLayoutIncidents->setObjectName("gridLayoutIncidents");
        lblIncidentMode = new QLabel(groupBoxIncidents);
        lblIncidentMode->setObjectName("lblIncidentMode");

        gridLayoutIncidents->addWidget(lblIncidentMode, 0, 0, 1, 1);

        cbIncidentMode = new QComboBox(groupBoxIncidents);
        cbIncidentMode->addItem(QString());
        cbIncidentMode->addItem(QString());
        cbIncidentMode->addItem(QString());
        cbIncidentMode->setObjectName("cbIncidentMode");

        gridLayoutIncidents->addWidget(cbIncidentMode, 0, 1, 1, 1);

        lblIncidentValue = new QLabel(groupBoxIncidents);
        lblIncidentValue->setObjectName("lblIncidentValue");

        gridLayoutIncidents->addWidget(lblIncidentValue, 0, 2, 1, 1);

        sbIncidentValue = new QDoubleSpinBox(groupBoxIncidents);
        sbIncidentValue->setObjectName("sbIncidentValue");
        sbIncidentValue->setDecimals(2);
        sbIncidentValue->setMaximum(1000000.000000000000000);
        sbIncidentValue->setValue(10.000000000000000);

        gridLayoutIncidents->addWidget(sbIncidentValue, 0, 3, 1, 1);

        btnApplyIncident = new QPushButton(groupBoxIncidents);
        btnApplyIncident->setObjectName("btnApplyIncident");

        gridLayoutIncidents->addWidget(btnApplyIncident, 0, 4, 1, 1);

        btnClearIncident = new QPushButton(groupBoxIncidents);
        btnClearIncident->setObjectName("btnClearIncident");

        gridLayoutIncidents->addWidget(btnClearIncident, 0, 5, 1, 1);

        lblIncidentNote = new QLabel(groupBoxIncidents);
        lblIncidentNote->setObjectName("lblIncidentNote");

        gridLayoutIncidents->addWidget(lblIncidentNote, 1, 0, 1, 6);


        verticalLayout_Closures->addWidget(groupBoxIncidents);

        tabWidget->addTab(tabClosuresIncidents, QString());

        verticalLayout_right->addWidget(tabWidget);

        splitter->addWidget(rightPanel);

        horizontalLayout->addWidget(splitter);

        SecondStructuresProjectMoisesCalderonClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(SecondStructuresProjectMoisesCalderonClass);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 995, 21));
        SecondStructuresProjectMoisesCalderonClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(SecondStructuresProjectMoisesCalderonClass);
        mainToolBar->setObjectName("mainToolBar");
        SecondStructuresProjectMoisesCalderonClass->addToolBar(Qt::ToolBarArea::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(SecondStructuresProjectMoisesCalderonClass);
        statusBar->setObjectName("statusBar");
        SecondStructuresProjectMoisesCalderonClass->setStatusBar(statusBar);

        retranslateUi(SecondStructuresProjectMoisesCalderonClass);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(SecondStructuresProjectMoisesCalderonClass);
    } // setupUi

    void retranslateUi(QMainWindow *SecondStructuresProjectMoisesCalderonClass)
    {
        SecondStructuresProjectMoisesCalderonClass->setWindowTitle(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "SecondStructuresProjectMoisesCalderon", nullptr));
        label->setText(QString());
        groupAddStation->setTitle(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Agregar Estacion", nullptr));
        labelStationId->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Estacion ID", nullptr));
        txtStationId->setPlaceholderText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Estacion ID", nullptr));
        labelStationName->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Nombre", nullptr));
        txtStationName->setPlaceholderText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Nombre", nullptr));
        btnAddStation->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Agregar", nullptr));
        btnDeleteStation->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Borrar", nullptr));
        btnSearchStation->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Buscar", nullptr));
        groupStations->setTitle(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Estaciones", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tblStations->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tblStations->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Nombre", nullptr));
        groupAddConnection->setTitle(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Agregar Conexion", nullptr));
        labelOrigin->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Origen", nullptr));
        labelDestination->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Destino", nullptr));
        labelTime->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Tiempo", nullptr));
        cbTime->setItemText(0, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "4 min", nullptr));
        cbTime->setItemText(1, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "5 min", nullptr));
        cbTime->setItemText(2, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "6 min", nullptr));
        cbTime->setItemText(3, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "7 min", nullptr));
        cbTime->setItemText(4, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "8 min", nullptr));
        cbTime->setItemText(5, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "9 min", nullptr));
        cbTime->setItemText(6, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "10 min", nullptr));
        cbTime->setItemText(7, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "11 min", nullptr));
        cbTime->setItemText(8, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "12 min", nullptr));

        btnAddConnection->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Agregar", nullptr));
        btnDeleteConnection->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Borrar", nullptr));
        btnSearchConnection->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Buscar", nullptr));
        groupConnections->setTitle(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Conexiones", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tblConnections->horizontalHeaderItem(0);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Origen", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tblConnections->horizontalHeaderItem(1);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Destino", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tblConnections->horizontalHeaderItem(2);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Tiempo", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabStations), QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Estaciones y Conexiones", nullptr));
        groupAlgorithmSelection->setTitle(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Seleccion de Algoritmo", nullptr));
        lblAlgorithm->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Algoritmo", nullptr));
        comboAlgorithmSelection->setItemText(0, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Busqueda en Amplitud (BFS)", nullptr));
        comboAlgorithmSelection->setItemText(1, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Busqueda en Profundidad (DFS)", nullptr));
        comboAlgorithmSelection->setItemText(2, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Algoritmo de Prim", nullptr));
        comboAlgorithmSelection->setItemText(3, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Algoritmo de Kruskal", nullptr));
        comboAlgorithmSelection->setItemText(4, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Algoritmo de Dijkstra", nullptr));
        comboAlgorithmSelection->setItemText(5, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Algoritmo de Floyd-Warshall", nullptr));

        btnRunAlgorithm->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Ejecutar", nullptr));
        lblAlgSource->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Origen:", nullptr));
        lblAlgTarget->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Destino:", nullptr));
        btnClean->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Limpiar", nullptr));
        groupAlgorithmOutput->setTitle(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Resultado", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabAlgorithms), QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Algoritmos", nullptr));
        groupBoxClosures->setTitle(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Cierre de Vias", nullptr));
        btnSaveClosures->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Guardar Cierres", nullptr));
        btnOpenSelected->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Abrir Ruta Seleccionada", nullptr));
        btnLoadClosures->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Cargar Cierres", nullptr));
        btnCloseSelected->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Cerrar Ruta Seleccionada", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tblCIConnections->horizontalHeaderItem(0);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Desde", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tblCIConnections->horizontalHeaderItem(1);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Hacia", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tblCIConnections->horizontalHeaderItem(2);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Tiempo Base", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = tblCIConnections->horizontalHeaderItem(3);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Cerrada", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = tblCIConnections->horizontalHeaderItem(4);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Retraso (min)", nullptr));
        groupBoxIncidents->setTitle(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Incidentes (Accidentes)", nullptr));
        lblIncidentMode->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Modo:", nullptr));
        cbIncidentMode->setItemText(0, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "+Minutos", nullptr));
        cbIncidentMode->setItemText(1, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "+Porcentaje", nullptr));
        cbIncidentMode->setItemText(2, QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Multiplicador", nullptr));

        lblIncidentValue->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Valor:", nullptr));
        btnApplyIncident->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Aplicar Seleccion", nullptr));
        btnClearIncident->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Limpiar Seleccion", nullptr));
        lblIncidentNote->setText(QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Nota: los incidentes aumentan el tiempo efectivo usado por los algoritmos; los cierres hacen que las aristas no se puedan usar.", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabClosuresIncidents), QCoreApplication::translate("SecondStructuresProjectMoisesCalderonClass", "Cierres e Incidentes", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SecondStructuresProjectMoisesCalderonClass: public Ui_SecondStructuresProjectMoisesCalderonClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SECONDSTRUCTURESPROJECTMOISESCALDERON_H
