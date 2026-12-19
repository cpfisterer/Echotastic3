#include "mainwindow.h"
#include "ui_mainwindow.h"


//---------------------------------------------------------------
//  Constructor and destructor for the MainWindow class
//---------------------------------------------------------------
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    qApp->installEventFilter(this);
    ui->setupUi(this);
    sonarData = nullptr;
    currentDirectory = QDir::currentPath();
    settingsDialog = new SettingsDialog(this);
    settingsDialog->setBackgroundColor(QColor(255,255,255,255));
    settingsDialog->setUpstreamColor(QColor(255,0,255,255));
    settingsDialog->setDownstreamColor(QColor(50,50,255,255));
    settingsDialog->setBackground(QColor(0,0,0,255));
    settingsDialog->setLowColor(QColor(0,0,50,255));
    settingsDialog->setMidColor(QColor(50,50,150,255));
    settingsDialog->setUpperColor(QColor(255,255,255,255));
    configName = QString("Settings.cfg");
    initializeColorMaps();
    this->initializeColorList();
    viewer = new EWidget(this);
    didsonWindow = new DIDSONWindow(nullptr);
    ui->scrollArea->setWidget(viewer);
    setColorMaps();
    this->statusBar()->setMinimumWidth(2);
    marksDialog = new MarksDialog(this);
    marksDialog->setData(viewer->getMarkList());
    zoomWindow = new ZoomWindow(nullptr);
    oScopeWindow = new PlotWindow(nullptr);
    xRangeWindow = new PlotWindow(nullptr);
    yRangeWindow = new PlotWindow(nullptr);
    XYWindow = new PlotWindow(nullptr);
    configWindow = new Configuration(nullptr);
    setupActions();
    loadSettings();
    setSettings();
    rangeTimeLabel = new QLabel;
    retrieveOperatorInitials();
    ui->statusBar->addPermanentWidget(rangeTimeLabel);
    ui->horizontalRuler->setType(RulerWidget::horizontal);
    ui->verticalRuler->setType(RulerWidget::vertical);
    ui->corner->setType(RulerWidget::corner); 
    this->initializePlotWindows();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete sonarData;
}

//---------------------------------------------------------------
//  about()
//  Responds to aboutAction menu item and displays application
//  about window.
//---------------------------------------------------------------
void MainWindow::about(){
    AboutDialog aboutWindow;
    aboutWindow.exec();
}

//---------------------------------------------------------------
//  addSetting()
//  Creates a new setting action and setting, appends to the
//  setting list and adds to the settings menu.
//---------------------------------------------------------------
void MainWindow::addSetting(){
    SettingAction *newSetting = new SettingAction(this);
    ui->menuSettings->addAction(newSetting);
    settings.append(newSetting);
    removeSettingCheckMarks();
    newSetting->setChecked(true);
    connect(newSetting, SIGNAL(triggered(SettingAction*)), this, SLOT(selectSetting(SettingAction*)));
    this->selectSetting(newSetting);
}

//---------------------------------------------------------------
//  addColor()
//  Creates a new color action.
//---------------------------------------------------------------
void MainWindow::addColor(ColorAction *newColor){
    ui->menuColor_Map_2->addAction(newColor);
    colors.append(newColor);
    this->removeColorCheckMarks();
    connect(newColor, SIGNAL(triggered(ColorAction*)), this, SLOT(selectColor(ColorAction*)));
}

//---------------------------------------------------------------
//  applySettings()
//  This slot is called when the user hits the apply button
//  in the settings dialog window.
//---------------------------------------------------------------
void MainWindow::applySettings(){
    viewer->setColors(settingsDialog->getBackgroundColor(),settingsDialog->getUpstreamColor(),settingsDialog->getDownstreamColor());
    if(sonarData){
        sonarData->setRotate(ui->actionRotate->isChecked());
        if(ui->actionColor_By_Angle->isChecked()){
            ui->legend->setUnits(QString(QChar(176)));
            if(settingsDialog->getUseVerticalAngle()){
                ui->legend->setRangeValues(-1*sonarData->getVerticalBeamWidth()/2,sonarData->getVerticalBeamWidth()/2);
            }
            else{
                if(!strcmp(sonarData->getManufacturer(),"DIDSON")){
                    DIDSONData *dData = reinterpret_cast<DIDSONData*>(sonarData);
                    float width = dData->getIndividualBeamWidth()*float(dData->getNumberOfBeamsToAverage());
                    ui->legend->setRangeValues(-1*width/2,width/2);
                }
                else{
                    ui->legend->setRangeValues(-1*sonarData->getHorizontalBeamWidth()/2,sonarData->getHorizontalBeamWidth()/2);
                }
            }
        }
        else{
            if(settingsDialog->getUseVoltage() == false){
                ui->legend->setRangeValues(settingsDialog->getLowerThreshold(),settingsDialog->getUpperThreshold());
                ui->legend->setUnits(tr("dB"));
            }
            else{
                ui->legend->setRangeValues(settingsDialog->getMinVoltage(),settingsDialog->getMaxVoltage());
                ui->legend->setUnits(tr("v"));
            }
        }
        sonarData->setNumberToAverage(settingsDialog->getNumberOfPingsToAverage());
        sonarData->setAlpha(settingsDialog->getAlpha());
        sonarData->setTVG(settingsDialog->getTVG());
        sonarData->calculateBackground();
        this->setRotate();
        if(!strcmp(sonarData->getManufacturer(),"DIDSON")){
        }
        this->initializePlotWindows();
    }
    this->initializeUserColorMap();
    ui->legend->setReverse(settingsDialog->getReverseAngle());
    viewer->setUseVoltage(settingsDialog->getUseVoltage());
    viewer->setMaxVoltage(settingsDialog->getMaxVoltage());
    viewer->setMinVoltage(settingsDialog->getMinVoltage());
    viewer->setBackgroundCutoff(settingsDialog->getCutoff());
    viewer->setDisplayTransparency(settingsDialog->getDisplayTransparency());
    viewer->setDisplayVertical(settingsDialog->getUseVerticalAngle());
    viewer->setThresholds(settingsDialog->getLowerThreshold(),settingsDialog->getUpperThreshold());
    viewer->setScalers(settingsDialog->getRangeScaler(), settingsDialog->getTimeScaler());
    viewer->setDoConvolve(settingsDialog->getGaussian());
    viewer->setDoLowpass(settingsDialog->getLowpass());
    viewer->setDoMedian(settingsDialog->getMedian());
    viewer->setNumberEchoesPerTrace(settingsDialog->getMinimumNumberPixels());
    viewer->setGammaContrast(settingsDialog->getGamma(),settingsDialog->getContrast());
    viewer->setABParameters(settingsDialog->getABParmaters());
    viewer->setUseABTracker(settingsDialog->getUseABTracker());
    viewer->setMinRange(settingsDialog->getMinRange());
    viewer->setMaxRange(settingsDialog->getMaxRange());
    viewer->setReverseAngle(settingsDialog->getReverseAngle());
    didsonWindow->setLocationColor(settingsDialog->getPositionColor());
    didsonWindow->setBackgroundCutoff(settingsDialog->getVideoCutoff());
}

//---------------------------------------------------------------
//  autoMark()
//  Calls tracking function from within SonarData and receives
//  vector of traces.  Passes array of image processing filters.
//---------------------------------------------------------------
void MainWindow::autoMark(){
    if(sonarData){
        viewer->autoMark();
    }
}

//---------------------------------------------------------------
//  batchTrack()
//  Presents the user with a file open dialog window where they
//  can select multiple files, then opens them one at a time,
//  automatically tracks the files, and saves the track file.
//  Returns to the current file when done.
//---------------------------------------------------------------
void MainWindow::batchTrack(){
    autoMark();
// **Batch tracking currently disabled
//    char *name;
//    QByteArray tempByteArray;
//    QString type;

//    statusBar()->showMessage(tr("Batch Processing Files"));
//    for(int i = 0; i < fileList.count(); i++){
//        fileName = fileList.at(i);
//        type = fileName.right(3);
//        currentDirectory = QFileInfo(fileName).path();
//        tempByteArray = fileName.toAscii();
//        name = tempByteArray.data();
//        openFile(name,type);
//        if(sonarData && viewer->getMarkList()->count()>0){
//            int result = this->promptOverwrite();
//            switch(result){
//            case 0:
//                break;
//            case 1:
//                viewer->autoMark();
//                this->save();
//            }
//        }
//        else{
//            viewer->autoMark();
//            this->save();
//        }
//        fileIndex = i;
//    }
//    statusBar()->clearMessage();
//    ui->actionNext_File->setDisabled(true);
//    if(fileList.count()>1) ui->actionPrevious_File->setEnabled(true);
}

//---------------------------------------------------------------
//changeLocation()
//Slot is called when the cursor changes location in the echogram
//and changes marker location in the rulers.
//---------------------------------------------------------------
void MainWindow::changeLocation(int p){
    if(ui->actionRotate->isChecked()){
        ui->horizontalRuler->setLocation(p);
    }
    else{
        ui->verticalRuler->setLocation(p);
    }
}

//---------------------------------------------------------------
//changeLocation()
//Slot is called when the cursor changes location in the echogram
//and changes marker location in the rulers.
//---------------------------------------------------------------
void MainWindow::changeLocation(float s, float p){
    if(ui->actionRotate->isChecked()){
        ui->horizontalRuler->setLocation(int(p));
        ui->verticalRuler->setLocation(int(s));
    }
    else{
        ui->verticalRuler->setLocation(int(p));
        ui->horizontalRuler->setLocation(int(s));
    }
    sonarData->fillAllArrays(amplitude, range, xAngle, xPosition, yAngle, yPosition,int(p));
    oScopeWindow->redraw();
    xRangeWindow->redraw();
    yRangeWindow->redraw();
    XYWindow->redraw();
}


//---------------------------------------------------------------
//  changePingStats()
//  Changes the values in the pingStats dialog whenever the mouse
//  location in the echogram changes.
//---------------------------------------------------------------
void MainWindow::changePingStats(){
    //qDebug() << "changePingStats() called";
    configWindow->setFocus(sonarData->getFocus());
    configWindow->setHumidity(sonarData->getHumidity());
    configWindow->setCompass(sonarData->getCompass());
    configWindow->setPitch(sonarData->getPitch());
    configWindow->setRoll(sonarData->getRoll());
    configWindow->setStart(sonarData->getMinRange());
    configWindow->setLength((sonarData->getMaxRange()-sonarData->getMinRange()));
    configWindow->setTemperature(sonarData->getTemperature());
    configWindow->setPower(sonarData->getPower());
    configWindow->setGain(sonarData->getGain());
}

//---------------------------------------------------------------
//  changeSettings()
//  Displays the settings or preferences dialog box and then
//  changes settings if 'Ok' selected.
//---------------------------------------------------------------
void MainWindow::changeSettings(){
    bool didsonChanged=false;
    int status = settingsDialog->exec();
    // A return status of 0 is cancel, a status of 1 is ok
    if(status == 0){
        this->selectSetting(getCurrentSetting());
    }
    if(status == 1){
        Setting *setting = getCurrentSetting()->getSetting();

        if(sonarData){
            if((setting->sonarEqnAdjustment!=settingsDialog->getDidsonCorrection() || setting->numberOfCenterBeams!=settingsDialog->getNumberOfCenterBeams() ||
                 setting->useMaximum!=settingsDialog->getUseMaximumBeam()) && (QString("SMC/DIDSON").compare(sonarData->getManufacturer())==0 || QString("SMC/ARIS").compare(sonarData->getManufacturer())==0)){
                didsonChanged=true;
            }
        }
        setting->angleBackgroundRed=settingsDialog->getBackgroundColor().red();
        setting->angleBackgroundGreen = settingsDialog->getBackgroundColor().green();
        setting->angleBackgroundBlue = settingsDialog->getBackgroundColor().blue();
        setting->upstreamRed = settingsDialog->getUpstreamColor().red();
        setting->upstreamGreen = settingsDialog->getUpstreamColor().green();
        setting->upstreamBlue = settingsDialog->getUpstreamColor().blue();
        setting->downstreamRed = settingsDialog->getDownstreamColor().red();
        setting->downstreamGreen = settingsDialog->getDownstreamColor().green();
        setting->downstreamBlue = settingsDialog->getDownstreamColor().blue();
        setting->backgroundRed = settingsDialog->getBackground().red();
        setting->backgroundGreen = settingsDialog->getBackground().green();
        setting->backgroundBlue = settingsDialog->getBackground().blue();
        setting->lowerRed = settingsDialog->getLowColor().red();
        setting->lowerGreen = settingsDialog->getLowColor().green();
        setting->lowerBlue = settingsDialog->getLowColor().blue();
        setting->midRed = settingsDialog->getMidColor().red();
        setting->midGreen = settingsDialog->getMidColor().green();
        setting->midBlue = settingsDialog->getMidColor().blue();
        setting->upperRed = settingsDialog->getUpperColor().red();
        setting->upperGreen = settingsDialog->getUpperColor().green();
        setting->upperBlue = settingsDialog->getUpperColor().blue();
        setting->echoLowerThreshold = int(settingsDialog->getLowerThreshold());
        setting->echoUpperThreshold = int(settingsDialog->getUpperThreshold());
        setting->numberToAverage = settingsDialog->getNumberOfPingsToAverage();
        setting->alpha = settingsDialog->getAlpha();
        setting->tvg = settingsDialog->getTVG();
        setting->rScaler = settingsDialog->getRangeScaler();
        setting->tScaler = settingsDialog->getTimeScaler();
        setting->gamma = settingsDialog->getGamma();
        setting->contrast = settingsDialog->getContrast();
        setting->cutoff = settingsDialog->getCutoff();
        setting->videoCutoff = settingsDialog->getVideoCutoff();
        setting->useTransparency = settingsDialog->getDisplayTransparency();
        setting->useVertical = settingsDialog->getUseVerticalAngle();
        setting->sonarEqnAdjustment = settingsDialog->getDidsonCorrection();
        setting->useMaximum = settingsDialog->getUseMaximumBeam();
        setting->numberOfCenterBeams = settingsDialog->getNumberOfCenterBeams();
        setting->starboardShore = settingsDialog->getStarboard();
        setting->rangeOffset = settingsDialog->getRangeOffset();
        setting->sideScanCorrection = settingsDialog->getSideScanCorrection();
        setting->displayHighFrequency = settingsDialog->getDisplayHighFrequency();
        setting->displayLowFrequency = settingsDialog->getDisplayLowFrequency();
        setting->useVoltage = settingsDialog->getUseVoltage();
        setting->maxVoltage = settingsDialog->getMaxVoltage();
        setting->minVoltage = settingsDialog->getMinVoltage();
        setting->convolveFilter = settingsDialog->getGaussian();
        setting->lowpassFilter = settingsDialog->getLowpass();
        setting->medianFilter = settingsDialog->getMedian();
        setting->minimumNumberPixels = settingsDialog->getMinimumNumberPixels();
        setting->abparameters = settingsDialog->getABParmaters();
        setting->useABTracker = settingsDialog->getUseABTracker();
        setting->positionRed = settingsDialog->getPositionColor().red();
        setting->positionGreen = settingsDialog->getPositionColor().green();
        setting->positionBlue = settingsDialog->getPositionColor().blue();
        setting->minRange = settingsDialog->getMinRange();
        setting->maxRange = settingsDialog->getMaxRange();
        setting->reverseAngle = settingsDialog->getReverseAngle();
        applySettings();
    }
    if(didsonChanged==true){
        QMessageBox reopen;
        reopen.setText("A modified DIDSON setting requires file to be reloaded in order to take effect");
        reopen.setInformativeText("Do you want to reload the file at this time?");
        reopen.setStandardButtons(QMessageBox::No | QMessageBox::Yes);
        reopen.setDefaultButton(QMessageBox::Yes);
        int ret = reopen.exec();
        switch (ret) {
        case QMessageBox::No:
            break;
        case QMessageBox::Yes:
            this->openFileAtIndex(fileIndex);
            break;
        default:
            break;
        }
    }
}

//---------------------------------------------------------------
//changeVideoLowerThreshold()
//Slot is called when the lower threshold is changed in the video
//window and updates the current setting to this value.
//---------------------------------------------------------------
void MainWindow::changeVideoLowerThreshold(int value){
    this->getCurrentSetting()->getSetting()->vidLowerThreshold = value;
}

//---------------------------------------------------------------
//changeVideoUpperThreshold()
//Slot is called when the upper threshold is changed in the video
//window and updates the current setting to this value.
//---------------------------------------------------------------
void MainWindow::changeVideoUpperThreshold(int value){
    this->getCurrentSetting()->getSetting()->vidUpperThreshold = value;
}

//---------------------------------------------------------------
//  closeEvent()
//  Prompts the user whether to save the file, cancel quitting
//  the application, or to discard any potential changes.
//---------------------------------------------------------------
void MainWindow::closeEvent(QCloseEvent *event){
    this->quit();
    event->ignore();
}

//---------------------------------------------------------------
//  desktop()
//  Loops through all the available screens and returns the maximum bound
//---------------------------------------------------------------
QRect MainWindow::desktop(){
    int x=0,y=0,width=0,height=0;

    for (QScreen *screen : QGuiApplication::screens()) {
        QRect screenGeometry = screen->geometry();
        if(screenGeometry.x() < x){
            x = screenGeometry.x();
        }
        if(screenGeometry.y() < y) {
            y = screenGeometry.y();
        }
        if(screenGeometry.width() > width){
            width = screenGeometry.width();
        }
        if(screenGeometry.height() > height){
            height = screenGeometry.height();
        }
    }
    return QRect(x,y,width,height);
}

//---------------------------------------------------------------
// eventFilter()
// Intercepts key presses so that they can be handled no matter which
// window is active.
//---------------------------------------------------------------
bool MainWindow::eventFilter(QObject *obj, QEvent *event){
    if (event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
        switch(keyEvent->key()){
        case Qt::Key_Backspace:
            if(this->isActiveWindow()){
            viewer->deleteMarks();
                return true;
            }
            return false;   //Returns false to allow controls in other windows such as dialog or video to process backspace
        case Qt::Key_Delete:
            // Do not intercept Space if a modal dialog or popup menu is active
            if (QApplication::activeModalWidget() != nullptr ||
                QApplication::activePopupWidget() != nullptr) {
                return false;
            }
            if(this->isActiveWindow()){
                viewer->deleteMarks();
                return true;
            }
            return false;
        case Qt::Key_Space:
            // Do not intercept Space if a modal dialog or popup menu is active
            if (QApplication::activeModalWidget() != nullptr ||
                QApplication::activePopupWidget() != nullptr) {
                return false;
            }
            if(sonarData){
                // Do not intercept Space if a modal dialog or popup menu is active
                if (QApplication::activeModalWidget() != nullptr ||
                    QApplication::activePopupWidget() != nullptr) {
                    return false;
                }
                if(!strcmp(sonarData->getManufacturer(),"SMC/DIDSON") || !strcmp(sonarData->getManufacturer(),"SMC/ARIS")){
                    didsonWindow->keyPressEvent(keyEvent);
                }
            }
            return true;
        case Qt::Key_Up:
            // Do not intercept Space if a modal dialog or popup menu is active
            if (QApplication::activeModalWidget() != nullptr ||
                QApplication::activePopupWidget() != nullptr) {
                return false;
            }
            if(sonarData){
                if(!strcmp(sonarData->getManufacturer(),"SMC/DIDSON") || !strcmp(sonarData->getManufacturer(),"SMC/ARIS")){
                    didsonWindow->keyPressEvent(keyEvent);
                }
            }
            return true;
        case Qt::Key_Down:
            // Do not intercept Space if a modal dialog or popup menu is active
            if (QApplication::activeModalWidget() != nullptr ||
                QApplication::activePopupWidget() != nullptr) {
                return false;
            }
            if(sonarData){
                if(!strcmp(sonarData->getManufacturer(),"SMC/DIDSON") || !strcmp(sonarData->getManufacturer(),"SMC/ARIS")){
                    didsonWindow->keyPressEvent(keyEvent);
                }
            }
            return true;
        case Qt::Key_Right:
            // Do not intercept Space if a modal dialog or popup menu is active
            if (QApplication::activeModalWidget() != nullptr ||
                QApplication::activePopupWidget() != nullptr) {
                return false;
            }
            if(sonarData){
                if(!strcmp(sonarData->getManufacturer(),"SMC/DIDSON") || !strcmp(sonarData->getManufacturer(),"SMC/ARIS")){
                    didsonWindow->keyPressEvent(keyEvent);
                }
            }
            return true;
        case Qt::Key_Left:
            // Do not intercept Space if a modal dialog or popup menu is active
            if (QApplication::activeModalWidget() != nullptr ||
                QApplication::activePopupWidget() != nullptr) {
                return false;
            }
            if(sonarData){
                if(!strcmp(sonarData->getManufacturer(),"SMC/DIDSON") || !strcmp(sonarData->getManufacturer(),"SMC/ARIS")){
                    didsonWindow->keyPressEvent(keyEvent);
                }
            }
            return true;
        case Qt::Key_End:
            ui->scrollArea->verticalScrollBar()->setValue(ui->scrollArea->verticalScrollBar()->maximum());
            return true;
        case Qt::Key_Home:
            ui->scrollArea->verticalScrollBar()->setValue(ui->scrollArea->verticalScrollBar()->minimum());
            return true;
        case Qt::Key_F:
            if(keyEvent->modifiers() & Qt::ControlModifier){
                ui->actionFreeze_Video->toggle();
                return true;
            }
            else{
                return false;
            }
        case Qt::Key_M:
            if(keyEvent->modifiers() & Qt::ControlModifier){
                ui->actionMarks->trigger();
                return true;
            }
            return false;
        default:
            return false;
        }
    }
    return false;
}

//---------------------------------------------------------------
//  exportData()
//  Exports a subset of the data defined by setting the
//  first and last ping/frame to be saved.
//---------------------------------------------------------------
void MainWindow::exportData(){
    ExportDataDialog *d = new ExportDataDialog();
    int start,end;
    QString saveFile;
    QByteArray tempByteArray;
    char *name;

    if(sonarData){
        d->setInitialValues(1,1,sonarData->getNumberOfPings()-1);
        d->exec();
        if(d->result() == QDialog::Accepted){
            start = d->getStart();
            end = d->getEnd();
            if(start > end){
                int temp=start;
                start = end;
                end = temp;
            }
            if((end-start)<50){
                QMessageBox msgBox;
                msgBox.setText("Number of pings/frames was less than 50. Export not completed.");
                msgBox.exec();
                delete d;
                return;
            }
            saveFile = QFileDialog::getSaveFileName(this,tr("Export Data"),currentDirectory,tr("Sonar Files (*.ddf *.jsf *.raw *.smp)"));
            if(QString::compare(fileName,saveFile,Qt::CaseInsensitive)==0){
                QMessageBox msgBox;
                msgBox.setText("Current file and exported have the same name, please choose another name.");
                msgBox.exec();
                delete d;
                return;
            }
            else{
                tempByteArray = saveFile.toLocal8Bit();
                name = tempByteArray.data();
                sonarData->exportData(start,end,name);
            }
        }
    }
    delete d;
}

//---------------------------------------------------------------
//  exportEchogram()
//  Exports the current echogram as a jpg.
//  The exported image does not look as good as the on-screen
//  image so this option has been disabled.
//---------------------------------------------------------------
void MainWindow::exportEchogram(){
    QImage *currentView = new QImage(this->size(),QImage::Format_ARGB32);
    //QImage *currentView = new QImage(this->size(),QImage::Format_RGB32);
    QString str = "Echogram.jpg";

    this->render(currentView,QPoint(0,0),QRegion(this->rect()));
    currentView->save(str,"JPG",100);
}

//---------------------------------------------------------------
//  exportSamples()
//  Exports the sample data for the echogram, horizontal, and
//  vertical position.  Data is exported as a seperate comma
//  delimited table for each data type.
//---------------------------------------------------------------
void MainWindow::exportSamples(){
    ExportDataDialog *d = new ExportDataDialog();
    int start,end;
    QString saveFile;
    QByteArray tempByteArray;
    char *name;

    if(sonarData){
    d->setInitialValues(1,1,sonarData->getNumberOfPings()-1);
        d->exec();
        if(d->result() == QDialog::Accepted){
            start = d->getStart();
            end = d->getEnd();
            if(start > end){
                int temp=start;
                start = end;
                end = temp;
            }
            saveFile = QFileDialog::getSaveFileName(this,tr("Export Data"),currentDirectory,tr("Text Files (*.txt *.csv)"));
            tempByteArray = saveFile.toLocal8Bit();
            name = tempByteArray.data();
            sonarData->exportPings(start,end,name);
        }
    }
    delete d;
}

//---------------------------------------------------------------
//  getCurrentColor()
//  Returns the currently checked color action.
//---------------------------------------------------------------
ColorAction *MainWindow::getCurrentColor(){
    int i;

    for(i = 0; i < colors.count(); i++){
        if(colors.at(i)->isChecked()){
            return colors.at(i);
        }
    }
    return colors.at(0);
}

//---------------------------------------------------------------
//  getCurrentColorIndex()
//  Returns the index of the currently selected color map.
//---------------------------------------------------------------
int MainWindow::getCurrentColorIndex(){
    int i;

    for(i = 0; i < colors.count(); i++){
        if(colors.at(i)->isChecked()){
            return i;
        }
    }
    return 0;
}

//---------------------------------------------------------------
//  getCurrentSetting()
//  Returns the currently checked setting action.
//---------------------------------------------------------------
SettingAction *MainWindow::getCurrentSetting(){
    int i;

    for(i = 0; i < settings.count(); i++){
        if(settings.at(i)->isChecked()){
            return settings.at(i);
        }
    }
    return settings.at(0);//Defaults to the first setting if nothing checked
}

//---------------------------------------------------------------
//  initializeColorList()
//  Sets each element in the color list with a color action.
//---------------------------------------------------------------
void MainWindow::initializeColorList(){
    int i;
    ColorAction *c;

    for(i = 0; i < 12; i++){
        c = new ColorAction(this);
        switch(i){
        case 0:
            c->setMap(amberColorMap);
            c->setName(tr("Amber"));
            break;
        case 1:
            c->setMap(BioSonicsColorMap);
            c->setName(tr("BioSonics"));
            break;
        case 2:
            c->setMap(bwColorMap);
            c->setName(tr("Black and White"));
            break;
        case 3:
            c->setMap(blueColorMap);
            c->setName(tr("Blue"));
            break;
        case 4:
            c->setMap(blueGreenRedColorMap);
            c->setName(tr("Blue Green Red"));
            break;
        case 5:
            c->setMap(brownColorMap);
            c->setName(tr("Brown"));
            break;
        case 6:
            c->setMap(brownWhiteColorMap);
            c->setName(tr("Brown/White"));
            break;
        case 7:
            c->setMap(greenColorMap);
            c->setName(tr("Green"));
            break;
        case 8:
            c->setMap(HTIColorMap);
            c->setName(tr("HTI"));
            break;
        case 9:
            c->setMap(SimradColorMap);
            c->setName(tr("Simrad"));
            break;
        case 10:
            c->setMap(wbColorMap);
            c->setName(tr("White and Black"));
            break;
        case 11:
            c->setMap(userMap);
            c->setName(tr("User Defined"));
            break;
        default:
            c->setMap(amberColorMap);
            c->setName(tr("Amber"));
            break;
        }
        this->addColor(c);
    }
    colors.at(2)->setChecked(true);
}

//---------------------------------------------------------------
//  initializeColorMaps()
//  sets the RGB color values of the color maps used to convert
//  from grayscale to color.
//---------------------------------------------------------------
void MainWindow::initializeColorMaps(){
    int i;

    this->initializeUserColorMap();
    //  Initialize the simple 3 color maps
    for(i = 0; i < 128; i++){
        blueColorMap[i].red = uchar(i);blueColorMap[i].green = uchar(i);blueColorMap[i].blue = uchar(i*2);
        amberColorMap[i].red = uchar(i*2);amberColorMap[i].green = uchar(i/1.75);amberColorMap[i].blue = uchar(i/8);
        greenColorMap[i].red = uchar(0.002*i*i+0.4405*i); greenColorMap[i].green = uchar(i);greenColorMap[i].blue = uchar(i);
        bwColorMap[i].red = uchar(i);bwColorMap[i].green = uchar(i);bwColorMap[i].blue = uchar(i);
        wbColorMap[i].red = uchar(255-i);wbColorMap[i].green = uchar(255-i);wbColorMap[i].blue = uchar(255-i);
        blueGreenRedColorMap[i].red=0;blueGreenRedColorMap[i].green=uchar(i*2);blueGreenRedColorMap[i].blue=uchar(256-i*2);
        brownColorMap[i].red = uchar(i);brownColorMap[i].green = uchar(i/1.2);brownColorMap[i].blue = uchar(i/8);
        brownWhiteColorMap[i].red = uchar(fmin(255,i*1.7));brownWhiteColorMap[i].green = uchar(fmin(255,i));brownWhiteColorMap[i].blue = 0;
    }
    for(i = 128; i < 256; i++){
        blueColorMap[i].red = uchar(i);blueColorMap[i].green = uchar(i);blueColorMap[i].blue = uchar(255);
        amberColorMap[i].red = 255;amberColorMap[i].green = uchar(66+(i-128)*1.45);amberColorMap[i].blue = uchar((256-i)/8);
        greenColorMap[i].red = uchar(0.002*i*i+0.4405*i); greenColorMap[i].green = uchar(i);greenColorMap[i].blue = uchar(i);
        bwColorMap[i].red = uchar(i);bwColorMap[i].green = uchar(i);bwColorMap[i].blue = uchar(i);
        wbColorMap[i].red = uchar(255-i);wbColorMap[i].green = uchar(255-i);wbColorMap[i].blue = uchar(255-i);
        blueGreenRedColorMap[i].red=uchar(i-128)*2;blueGreenRedColorMap[i].green=uchar(255-(i-128)*2);blueGreenRedColorMap[i].blue=0;
        brownColorMap[i].red = uchar(i);brownColorMap[i].green = uchar(i/1.2);brownColorMap[i].blue = uchar(i/8);
        brownWhiteColorMap[i].red = uchar(fmin(255,i*1.7));brownWhiteColorMap[i].green = uchar(fmin(255,i));brownWhiteColorMap[i].blue = uchar((i-128)*2);
    }
    //  Initialize more complicated maps
    for(i = 0; i < 43; i++){
        HTIColorMap[i].red = 0;HTIColorMap[i].green = 0;HTIColorMap[i].blue = uchar(80+i*4);
        BioSonicsColorMap[i].red = uchar(i*2.9);BioSonicsColorMap[i].green = 0;BioSonicsColorMap[i].blue = uchar(i*2.9);
    }
    for(i = 43; i < 86; i++){
        HTIColorMap[i].red = 0;HTIColorMap[i].green = uchar((i-43)*5.9);HTIColorMap[i].blue = 255;
        BioSonicsColorMap[i].red = uchar(255-i*2.9);BioSonicsColorMap[i].green = 0;BioSonicsColorMap[i].blue = uchar(i*2.9);
    }
    for(i = 86; i < 128; i++){
        HTIColorMap[i].red = 0;HTIColorMap[i].green = 255;HTIColorMap[i].blue = uchar(255-(i-86)*5.9);
        BioSonicsColorMap[i].red = 0;BioSonicsColorMap[i].green = uchar((i-86)*5.9);BioSonicsColorMap[i].blue = 255;
    }
    for(i = 128; i < 171; i++){
        HTIColorMap[i].red = uchar((i-128)*5.9);HTIColorMap[i].green = 255;HTIColorMap[i].blue = 0;
        BioSonicsColorMap[i].red = 0;BioSonicsColorMap[i].green = 255;BioSonicsColorMap[i].blue = uchar(255-(i-128)*5.9);
    }
    for(i = 171; i < 213; i++){
        HTIColorMap[i].red = 255;HTIColorMap[i].green = uchar(255-(i-171)*5.9);HTIColorMap[i].blue = 0;
        BioSonicsColorMap[i].red = uchar((i-171)*5.9);BioSonicsColorMap[i].green = 255;BioSonicsColorMap[i].blue = 0;
    }
    for(i = 213; i < 256; i++){
        HTIColorMap[i].red = 255;HTIColorMap[i].green = 0;HTIColorMap[i].blue = uchar((i-213)*5.9);
        BioSonicsColorMap[i].red = 255;BioSonicsColorMap[i].green = uchar(255-(i-213)*5.9);BioSonicsColorMap[i].blue = 0;
    }
    BioSonicsColorMap[0].red = 255;BioSonicsColorMap[0].green = 255;BioSonicsColorMap[0].blue = 255;
    for(i = 0; i < 64; i++){
        SimradColorMap[i].red = 0; SimradColorMap[i].green = 0; SimradColorMap[i].blue = uchar(i*3.9);
    }
    for(i = 64; i < 128; i++){
        SimradColorMap[i].red = 0; SimradColorMap[i].green = uchar((i-64)*3.9); SimradColorMap[i].blue = uchar(255-(i-64)*3.9);
    }
    for(i = 128; i < 192; i++){
        SimradColorMap[i].red = uchar((i-128)*3.9); SimradColorMap[i].green = 255; SimradColorMap[i].blue = 0;
    }
    for(i = 192; i < 256; i++){
        SimradColorMap[i].red = 255; SimradColorMap[i].green = uchar(255-(i-192)*3.9); SimradColorMap[i].blue = 0;
    }
}

//---------------------------------------------------------------
//  initializePlotWindows()
//  Initializes the plot windows.  If the plot windows don't exist
//  create them.  If a new file is opened or the thresholds are
//  changed, must change values in the plot windows.
//---------------------------------------------------------------
void MainWindow::initializePlotWindows(){
    if(!oScopeWindow && !yRangeWindow && !xRangeWindow && !XYWindow){
        oScopeWindow = new PlotWindow();
        yRangeWindow = new PlotWindow();
        xRangeWindow = new PlotWindow();
        XYWindow = new PlotWindow();
    }
    oScopeWindow->setWindowTitle(tr("O-Scope"));
    yRangeWindow->setWindowTitle(tr("Range Y Plot"));
    xRangeWindow->setWindowTitle(tr("Range X Plot"));
    XYWindow->setWindowTitle(tr("XY Plot"));;
    oScopeWindow->setReverseYAxis(true);
    yRangeWindow->setReverseYAxis(true);
    xRangeWindow->setReverseYAxis(true);
    XYWindow->setReverseYAxis(true);
    if(sonarData){
        float degToRad = float(3.1415926/180);

        oScopeWindow->setNumberOfPoints(sonarData->getNumberOfSamples());
        yRangeWindow->setNumberOfPoints(sonarData->getNumberOfSamples());
        xRangeWindow->setNumberOfPoints(sonarData->getNumberOfSamples());
        XYWindow->setNumberOfPoints(sonarData->getNumberOfSamples());
        oScopeWindow->setAngles(0.0, 0.0);
        yRangeWindow->setAngles(0.0, sonarData->getVerticalBeamWidth());
        xRangeWindow->setAngles(sonarData->getHorizontalBeamWidth(), 0.0);
        XYWindow->setAngles(sonarData->getHorizontalBeamWidth(),sonarData->getVerticalBeamWidth());
        oScopeWindow->setDrawLine(true);
        yRangeWindow->setDrawPoints(true);
        yRangeWindow->setDrawBeam(true);
        xRangeWindow->setDrawPoints(true);
        xRangeWindow->setDrawBeam(true);
        XYWindow->setDrawPoints(true);
        XYWindow->setDrawBeam(true);
        oScopeWindow->setXLimits(sonarData->getRange(0),sonarData->getRange(sonarData->getNumberOfSamples()));
        oScopeWindow->setYLimits(settingsDialog->getLowerThreshold(),settingsDialog->getUpperThreshold());
        yRangeWindow->setXLimits(sonarData->getRange(0),sonarData->getRange(sonarData->getNumberOfSamples()));
        yRangeWindow->setYLimits(-1*sonarData->getRange(sonarData->getNumberOfSamples())*(tan(degToRad*sonarData->getVerticalBeamWidth()/2)),
                                 sonarData->getRange(sonarData->getNumberOfSamples())*(tan(degToRad*sonarData->getVerticalBeamWidth()/2)));
        xRangeWindow->setXLimits(sonarData->getRange(0),sonarData->getRange(sonarData->getNumberOfSamples()));
        xRangeWindow->setYLimits(-1*sonarData->getRange(sonarData->getNumberOfSamples())*(tan(degToRad*sonarData->getHorizontalBeamWidth()/2)),
                                 sonarData->getRange(sonarData->getNumberOfSamples())*(tan(degToRad*sonarData->getHorizontalBeamWidth()/2)));
        XYWindow->setXLimits(-1*sonarData->getHorizontalBeamWidth()/2,sonarData->getHorizontalBeamWidth()/2);
        XYWindow->setYLimits(-1*sonarData->getVerticalBeamWidth()/2,sonarData->getVerticalBeamWidth()/2);
        yRangeWindow->setThreshold(settingsDialog->getLowerThreshold());
        xRangeWindow->setThreshold(settingsDialog->getLowerThreshold());
        XYWindow->setThreshold(settingsDialog->getLowerThreshold());
        oScopeWindow->setData(range,amplitude,amplitude);
        yRangeWindow->setData(range,yPosition,amplitude);
        xRangeWindow->setData(range,xPosition,amplitude);
        XYWindow->setData(xAngle,yAngle,amplitude);
    }
}

//---------------------------------------------------------------
//  initializeUserColorMap()
//  Creates the colormap based on the color settings in the
//  Color tab of the Settings dialog.
//---------------------------------------------------------------
void MainWindow::initializeUserColorMap(){
    int i;
    QColor color1,color2;

    color1 = settingsDialog->getLowColor();
    color2 = settingsDialog->getMidColor();
    for(i = 0; i < 128; i++){
        float div = float(i/128.0);
        userMap[i].red = uchar(float(color1.red())+float(color2.red()-color1.red())*div);
        userMap[i].green = uchar(float(color1.green())+float(color2.green()-color1.green())*div);
        userMap[i].blue = uchar(float(color1.blue())+float(color2.blue()-color1.blue())*div);
    }
    color1 = settingsDialog->getMidColor();
    color2 = settingsDialog->getUpperColor();
    for(i = 128; i < 256; i++){
        float div = float((i-128)/128.0);
        userMap[i].red = uchar(float(color1.red())+float(color2.red()-color1.red())*div);
        userMap[i].green = uchar(float(color1.green())+(color2.green()-color1.green())*div);
        userMap[i].blue = uchar(float(color1.blue())+float(color2.blue()-color1.blue())*div);
    }
    userMap[0].red = uchar(settingsDialog->getBackground().red());
    userMap[0].green = uchar(settingsDialog->getBackground().green());
    userMap[0].blue = uchar(settingsDialog->getBackground().blue());
}

//---------------------------------------------------------------
// loadFisheye()
// Loads marks exported from Fisheye software
//---------------------------------------------------------------
void MainWindow::loadFisheye(){
    MarkList *marks = viewer->getMarkList();
    Mark *mark;
    char *name;
    char op[4] = "AUT", buffer[255];
    QFileInfo fileInfo(fileName);
    QString directory = fileInfo.path();
    QString baseName = fileInfo.completeBaseName();
    QString newFileName = QString("FCe_%1_ID_.txt").arg(baseName);
    QString newPath = QDir(directory).filePath(newFileName);
    QByteArray tempByteArray = newPath.toLocal8Bit();

    name = tempByteArray.data();
    //qDebug() << "Fisheye file loading:" << name;
    std::ifstream file(name);

    if (!file.is_open()) {
        marksDialog->dataChanged();
        return;                             //No existing fisheye file
    }

    std::string line;
    // Skip the first 3 lines (Title, Column Headers, Dashes)
    for (int i = 0; i < 3; ++i) {
        if (!std::getline(file, line)) return;
    }
    marks->clear();
    // Read data row by row
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '-') continue; // Skip empty lines or trailing dashes

        std::stringstream ss(line);
        int fileIdx, total;
        double dR, LdR, aspect;
        std::string dir, time, date;
        mark = new Mark();

        // Skip 'File' and 'Total' columns, then grab what we need
        if (ss >> fileIdx >> total >> mark->pingNumber >> dir >> mark->range >> mark->xangle >> mark->length >> dR >> LdR >> aspect >> time >> date) {
            mark->time = mark->pingNumber/sonarData->getPingRate()/60;  //Calculate the elapsed minutes since the file was started
            mark->sample = (mark->range-sonarData->getStartRange())*sonarData->getSamplesPerMeter(); //Calculate the sample based on the range number
            //Convert direction to numeric (1 for upstream, -1 for downstream or zero for indeterminant)
            if(dir == "Up"){
                mark->direction = 1;
            }
            else if(dir == "Down"){
                mark->direction = -1;
            }
            strcpy(mark->op,op);
            marks->add(mark);
        }
    }
    marksDialog->dataChanged();
}

//---------------------------------------------------------------
//  loadMarks()
//  Loads the marks file with the same name as the sonar file
//  by looking in the same directory for a file with the same
//  name, but with .txt appended to the end.
//---------------------------------------------------------------
void MainWindow::loadMarks(){
    FILE* file;
    MarkList *marks = viewer->getMarkList();
    Mark *mark;
    char *name;
    char op[4] = "xxx",buffer[255];
    int sample,pingNumber;
    float t,r,a,xa,ya,d,l,area,version;
    int i;
    QString newFileName = QString(fileName+".txt");
    QByteArray tempByteArray;

    tempByteArray = newFileName.toLocal8Bit();
    name = tempByteArray.data();
    if((file = fopen(name,"r"))==nullptr){
        marksDialog->dataChanged();
        return;                             //No existing marks file
    }
    fgets(buffer,255,file);                 //Get first line, should be "Version X.X" for version 2.0 and higher
    if(buffer[0]=='V') sscanf(buffer,"Version = %f",&version);
    else version=1.0;
    for(i = 0; i < 7-1*(version < float(2.0)); i++){
        fgets(buffer,255,file);             //Skip header rows
    }
    while(fgets(buffer,254,file)!=nullptr)
    {
        mark = new Mark();
        if(version < float(2.0)) sscanf(buffer,"%i\t%i\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f",&sample,&pingNumber,&t,&r,&a,&xa,&ya,&d,&l,&area);
        else sscanf(buffer,"%i\t%i\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\t%3s",&sample,&pingNumber,&t,&r,&a,&xa,&ya,&d,&l,&area,op);
        mark->sample = sample;
        mark->pingNumber = pingNumber;
        mark->time = t;
        mark->range = r;
        mark->amplitude = a;
        mark->xangle = xa;
        mark->yangle = ya;
        mark->direction = d;
        mark->length = l;
        mark->area = area;
        strcpy(mark->op,op);
        marks->add(mark);
    }
    marksDialog->dataChanged();
    fclose(file);
}

//---------------------------------------------------------------
//  loadSettings()
//  Attempts to load a file with the name "Last Setting.txt" from the
//  directory of the application if it exists.  Otherwise creates
//  a new default setting.
//---------------------------------------------------------------
void MainWindow::loadSettings(){
    FILE *file;
    char lastFile[500];

    if((file = fopen("Last Setting.txt","r"))){
        fgets(lastFile,500,file);
        this->loadSettings(lastFile);
        fclose(file);
    }
    else{
        addSetting();
        didsonWindow->setGeometry(0,50,427,700);
        zoomWindow->setGeometry(0,50,300,300);
        marksDialog->setGeometry(0,50,870,384);
        yRangeWindow->setGeometry(0,50,582,220);
        xRangeWindow->setGeometry(0,50,582,220);
        oScopeWindow->setGeometry(0,50,582,220);
        XYWindow->setGeometry(0,50,582,220);
        configWindow->setGeometry(0,50,377,450);
        configName = QString("Settings.cfg");
        return;
    }    
}

//---------------------------------------------------------------
//  loadSetting(*name)
//  Attempts to load the setting refered by name
//---------------------------------------------------------------
void MainWindow::loadSettings(char *name){
    FILE *file;
    int i,h,n,w,x,y;
    int showVideo,showMarks,showZoom,showYZ,showXZ,showAZ,showXY,showConfig,updateScreen;
    float version;

    QRect screenRect = QRect(desktop().x(),desktop().y(),desktop().width(),desktop().height());

    //qDebug() << "Open Setting:" << name;
    if((file = fopen(name,"r"))==nullptr){
        addSetting();
        didsonWindow->setGeometry(0,50,427,700);
        zoomWindow->setGeometry(0,50,300,300);
        marksDialog->setGeometry(0,50,870,384);
        yRangeWindow->setGeometry(0,50,582,220);
        xRangeWindow->setGeometry(0,50,582,220);
        oScopeWindow->setGeometry(0,50,582,220);
        XYWindow->setGeometry(0,50,582,220);
        configWindow->setGeometry(0,50,377,450);
        configName = QString("Settings.cfg");
        return;
    }
    else{
        for(i = 0; i < settings.count(); i++){
            ui->menuSettings->removeAction(settings.at(i));
        }
        settings.clear();
        fscanf(file,"Echotastic Configuration:%f\n",&version);
        fscanf(file,"Number of Settings:%i\n",&n);
        fscanf(file,"Echogram Window x=%i y=%i w=%i h=%i\n",&x,&y,&w,&h);
        x = int(fmin(screenRect.width()-50,fmax(screenRect.x(),x))); y=int(fmax(screenRect.y(),fmin(y,screenRect.height()-50)));
        this->setGeometry(x,y,w,h);
        fscanf(file,"DIDSON Window x=%i y=%i w=%i h=%i\n",&x,&y,&w,&h);
        this->setWindowLocation(didsonWindow,QRect(x,y,w,h));
        fscanf(file,"Zoom Window x=%i y=%i w=%i h=%i\n",&x,&y,&w,&h);
        this->setWindowLocation(zoomWindow,QRect(x,y,w,h));
        fscanf(file,"Marks Dialog x=%i y=%i w=%i h=%i\n",&x,&y,&w,&h);
        this->setWindowLocation(marksDialog,QRect(x,y,w,h));
        fscanf(file,"YZ Window x=%i y=%i w=%i h=%i\n",&x,&y,&w,&h);
        this->setWindowLocation(yRangeWindow,QRect(x,y,w,h));
        fscanf(file,"XZ x=%i y=%i w=%i h=%i\n",&x,&y,&w,&h);
        this->setWindowLocation(xRangeWindow,QRect(x,y,w,h));
        fscanf(file,"OScope x=%i y=%i w=%i h=%i\n",&x,&y,&w,&h);
        this->setWindowLocation(oScopeWindow,QRect(x,y,w,h));
        fscanf(file,"XY x=%i y=%i w=%i h=%i\n",&x,&y,&w,&h);
        this->setWindowLocation(XYWindow,QRect(x,y,w,h));
        fscanf(file,"Configuration Window x=%i y=%i w=%i h=%i\n",&x,&y,&w,&h);
        this->setWindowLocation(configWindow,QRect(x,y,w,h));
        fscanf(file,"Show Video:%i\n",&showVideo);
        fscanf(file,"Show Marks:%i\n",&showMarks);
        marksDialog->setVisible(showMarks);
        fscanf(file,"Show Zoom:%i\n",&showZoom);
        zoomWindow->setVisible(showZoom);
        fscanf(file,"Show YZ:%i\n",&showYZ);
        yRangeWindow->setVisible(showYZ);
        fscanf(file,"Show XZ:%i\n",&showXZ);
        xRangeWindow->setVisible(showXZ);
        fscanf(file,"Show AZ:%i\n",&showAZ);
        oScopeWindow->setVisible(showAZ);
        fscanf(file,"Show XY:%i\n",&showXY);
        XYWindow->setVisible(showXY);
        fscanf(file,"Show Configuration:%i\n",&showConfig);
        configWindow->setVisible(showConfig);        
        fscanf(file,"Update Entire Screen:%i\n",&updateScreen);
        ui->actionUpdate_Entire_Screen->setChecked(bool(updateScreen));
        for(i = 0; i < n; i++){
            //Read the individual strata settings
            SettingAction *newSetting = new SettingAction(this,file);
            ui->menuSettings->addAction(newSetting);
            settings.append(newSetting);
            connect(newSetting, SIGNAL(triggered(SettingAction*)), this, SLOT(selectSetting(SettingAction*)));
        }
        settings.at(0)->setChecked(true);
        this->selectSetting(settings.at(0));
        configName = QString(name);
        ui->menuSettings->setTitle(QString("Configuration-").append(QFileInfo(configName).baseName()));
    }
    fclose(file);
    if((file = fopen("Last Setting.txt","w"))){
        fputs(configName.toLocal8Bit().data(),file);
    }
    fclose(file);
}

bool MainWindow::mayLeave() {
    if (!sonarData || !viewer->getHasChanged()) return true;
    switch (promptSave()) {
    case QMessageBox::Save:    return save();
    case QMessageBox::Discard: return true;
    default:                   return false;
    }
}

//---------------------------------------------------------------
//  nextFile()
//  Opens the next file unless the current file is the last
//  file selected.
//---------------------------------------------------------------
void MainWindow::nextFile(){
    openFileAtIndex(fileIndex+1);
}

//---------------------------------------------------------------
//  open()
//  Displays a file open dialog box and retreives the list of
//  files to open.  Passes the first file to openFileAtIndex().
//---------------------------------------------------------------
void MainWindow::open(){
#ifdef INCLUDE_HTI
    fileList = QFileDialog::getOpenFileNames(this,tr("Open Files"), currentDirectory,tr("Sonar Files (*.ddf *.jsf *.raw *.smp *.aris *.dt4)"));
#else
    fileList = QFileDialog::getOpenFileNames(this,tr("Open Files"), currentDirectory,tr("Sonar Files (*.ddf *.jsf *.raw *.aris *.dt4)"));
#endif
    openFileAtIndex(0);
}

//---------------------------------------------------------------
//  openFile()
//  Clears any existing data, then open the file passed to it.
//---------------------------------------------------------------
void MainWindow::openFile(char *name,QString type){
    if(sonarData){
        viewer->setData(nullptr);
        didsonWindow->setData(nullptr);
        sonarData->disconnect();
        delete sonarData;
        sonarData = nullptr;
        configWindow->clearText();
        oScopeWindow->setData(nullptr,nullptr,nullptr);
        xRangeWindow->setData(nullptr,nullptr,nullptr);
        yRangeWindow->setData(nullptr,nullptr,nullptr);
        XYWindow->setData(nullptr,nullptr,nullptr);
        if(amplitude){
            delete [] amplitude;
            delete [] range;
            delete [] xAngle;
            delete [] xPosition;
            delete [] yAngle;
            delete [] yPosition;
        }
    }
    if(type.compare("raw")==0 || type.compare("RAW")==0){
        sonarData = new SimradData();
    }
    else if(type.compare("ddf")==0 || type.compare("DDF")==0){
        sonarData = new DIDSONData();
    }
    #ifdef INCLUDE_HTI
    else if(type.compare("smp")==0 || type.compare("SMP")==0){
        sonarData = new HTIData();
    }
    #endif
    else if(type.compare("jsf")==0 || type.compare("JSF")==0){
        sonarData = new EdgeTechData();
    }
    else if(type.compare("ris")==0 || type.compare("RIS")==0){      //QT only seems to recognize the last 3 characters
        sonarData = new ArisData();
    }
    else if(type.compare("dt4")==0 || type.compare("DT4")==0){
        sonarData = new BiosonicsData();
    }
    else{
        QMessageBox::information( this, tr("Filetype not recognized"), tr("Filetype %1 not recognized.").arg(type), QMessageBox::Ok);
    }
    if(sonarData){
        connect(sonarData, SIGNAL(appendText(QString)), configWindow, SLOT(appendText(QString)));
        if(!strcmp(sonarData->getManufacturer(),"SMC/DIDSON") || !strcmp(sonarData->getManufacturer(),"SMC/ARIS")){
            DIDSONData *data = reinterpret_cast<DIDSONData *>(sonarData);
            data->setNumberOfBeamsToAverage(settingsDialog->getNumberOfCenterBeams());
            data->setUseMaximumBeam(settingsDialog->getUseMaximumBeam());
            data->setDidsonCorrection(float(settingsDialog->getDidsonCorrection()));
        }
        if(!strcmp(sonarData->getManufacturer(),"EdgeTech")){
            EdgeTechData *data = reinterpret_cast<EdgeTechData *>(sonarData);
            data->setSideScanCorrection(settingsDialog->getSideScanCorrection());
            data->setRangeOffset(settingsDialog->getRangeOffset());
            data->setStarboardShore(settingsDialog->getStarboard());
            data->setDisplayHighFrequency(settingsDialog->getDisplayHighFrequency());
            data->setDisplayLowFrequency(settingsDialog->getDisplayLowFrequency());
        }
        bool result = sonarData->openFile(name);
        if(!result){
            QMessageBox::information( this, tr("Error opening file"), tr("Error opening file, try again."), QMessageBox::Ok);
            statusBar()->clearMessage();
            delete sonarData;
            sonarData=nullptr;
            return;
        }
        viewer->setData(sonarData);
        ui->scrollArea->verticalScrollBar()->setSliderPosition(ui->scrollArea->verticalScrollBar()->minimum());
        marksDialog->setDateLabel(sonarData->getStartTime().date().toString(QString("MM/dd/yyyy")));
        marksDialog->setStartTimeLabel(sonarData->getStartTime().time().toString(QString("hh:mm:ss")));
        marksDialog->setTotalTimeLabel(tr("%1").arg(double(sonarData->getEndTime().toSecsSinceEpoch()-sonarData->getStartTime().toSecsSinceEpoch())/60.0));
        setWindowTitle(fileName);
        this->loadMarks();       //If fisheye and echotastic text files both exist, echotastic takes precidence
        setSettings();
        marksDialog->setNumberLabel(tr("%1 Total/%2 Up/%3 Dn").arg(viewer->getMarkList()->count()).arg(viewer->getMarkList()->upstream()).arg(viewer->getMarkList()->downstream()));
        amplitude = new float[static_cast<std::size_t>(sonarData->getNumberOfSamples())];
        range = new float[static_cast<std::size_t>(sonarData->getNumberOfSamples())];
        xAngle = new float[static_cast<std::size_t>(sonarData->getNumberOfSamples())];
        xPosition = new float[static_cast<std::size_t>(sonarData->getNumberOfSamples())];
        yAngle = new float[static_cast<std::size_t>(sonarData->getNumberOfSamples())];
        yPosition = new float[static_cast<std::size_t>(sonarData->getNumberOfSamples())];
        sonarData->fillAllArrays(amplitude, range, xAngle, xPosition, yAngle, yPosition,1);
        this->initializePlotWindows();
        if(!strcmp(sonarData->getManufacturer(),"SMC/DIDSON") || !strcmp(sonarData->getManufacturer(),"SMC/ARIS")){
            DIDSONData *data = reinterpret_cast<DIDSONData *>(sonarData);
            didsonWindow->setData(reinterpret_cast<DIDSONData *>(sonarData));
            didsonWindow->show();
            ui->actionReverse->setChecked(data->getReverse());
        }
        else{
            didsonWindow->hide();
        }
    }
}

//---------------------------------------------------------------
//  openFileAtIndex()
//  Opens the file at the specified index if index is <= the
//  length of the file list array.
//---------------------------------------------------------------
void MainWindow::openFileAtIndex(int index){
    char *name;
    QByteArray tempByteArray;
    QString type;
    int result;

    if(sonarData){
        result = this->promptSave();
        switch(result){
        case QMessageBox::Save:
            this->save();
            break;
        case QMessageBox::Cancel:
            return;
        default:
            break;
        }
    }
    if(index>=0 && index<fileList.count()){
        statusBar()->showMessage(tr("Opening file"));
        fileIndex = index;
        fileName = fileList.at(fileIndex);
        type = fileName.right(3);
        currentDirectory = QFileInfo(fileName).path();
        tempByteArray = fileName.toLocal8Bit();
        name = tempByteArray.data();        
        openFile(name,type);
        statusBar()->clearMessage();
        if(fileIndex <= 0)ui->actionPrevious_File->setDisabled(true);
        else ui->actionPrevious_File->setEnabled(true);
        if(fileIndex>=(fileList.count()-1)) ui->actionNext_File->setDisabled(true);
        else ui->actionNext_File->setEnabled(true);
    }
}

//---------------------------------------------------------------
//  openSettings()
//  Prompts user for a name for the current setting and saves
//  the setting and updating the last setting used.
//---------------------------------------------------------------
void MainWindow::openSetting(){
    QString openFile;

    openFile = QFileDialog::getOpenFileName(this,tr("Open Setting"),QFileInfo(configName).absolutePath(),tr("Setting Files (*.cfg)"));
    if(openFile.compare("") !=0 ){
        this->loadSettings(openFile.toLocal8Bit().data());
    }
}

//---------------------------------------------------------------
//  previousFile()
//  Opens the file before the current file unless the current
//  file is the first file.
//---------------------------------------------------------------
void MainWindow::previousFile(){
    openFileAtIndex(fileIndex-1);
}

//---------------------------------------------------------------
//  promptOverwrite()
//  Prompts the user whether to overwrite current mark file
//  when batch processing.
//---------------------------------------------------------------
int MainWindow::promptOverwrite(){
    QMessageBox msgBox;
    QPushButton *overwriteButton = msgBox.addButton(tr("Overwrite"),QMessageBox::ActionRole);
    QPushButton *skipButton = msgBox.addButton(tr("Skip File"),QMessageBox::ActionRole);

    msgBox.setText(tr("Mark File Already Exists"));
    msgBox.setInformativeText(tr("Would you like to overwrite the marks?"));
    msgBox.setDefaultButton(skipButton);
    msgBox.setIcon(QMessageBox::Critical);
    msgBox.exec();

    if(msgBox.clickedButton() == overwriteButton){
        return 1;
    }

    return 0;
}

//---------------------------------------------------------------
//  promptSave()
//  Prompts the user to save the curent document and returns the
//  result as an integer.
//---------------------------------------------------------------
int MainWindow::promptSave(){
    QMessageBox msgBox;
    int result;

    msgBox.setText(tr("Document May Not Have Been Saved"));
    msgBox.setInformativeText(tr("Would you like to save the current document?"));
    msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Save);
    msgBox.setIcon(QMessageBox::Critical);
    result = msgBox.exec();

    return result;
}

//---------------------------------------------------------------
//  quit()
//  If a file has been loaded and modified, prompt to save before exiting.
//---------------------------------------------------------------
void MainWindow::quit(){
    //int result;
    if(this->mayLeave()){
        exit(0);
    }
    /*if(sonarData && viewer->getHasChanged()){
        result = this->promptSave();
        switch(result){
        case QMessageBox::Save:
            this->save();
            break;
        case QMessageBox::Cancel:
            return;
        default:
            break;
        }
    }
    exit(0);*/
}

//---------------------------------------------------------------
//  removeSetting()
//  Removes the currently selected setting from the menu and the
//  settings list.  First checks to make sure there are more than
//  one setting.  Once setting is removed, select the first
//  setting in the list.
//---------------------------------------------------------------
void MainWindow::removeSetting(){
    int i;

    if(settings.count()>1){
        for(i = 0; i < settings.count(); i++){
            SettingAction *s = settings.at(i);
            if(s->isChecked()){
                s->disconnect();
                ui->menuSettings->removeAction(s);
                settings.removeAt(i);
                settings.at(0)->setChecked(true);
                selectSetting(settings.at(0));
                //Change settings
                return;
            }
        }
    }
}

//---------------------------------------------------------------
//  removeColorCheckMarks()
//  Removes checkmarks for each color action.  The calling functio
//  then needs to select itself as the current color.
//---------------------------------------------------------------
void MainWindow::removeColorCheckMarks(){
    int i;

    for(i = 0; i < colors.count(); i++){
        colors.at(i)->setChecked(false);
    }
}

//---------------------------------------------------------------
//  removeSettingCheckMarks()
//  Removes the checkmarks on all settings.  The calling function
//  will then need to select the appropriate setting.
//---------------------------------------------------------------
void MainWindow::removeSettingCheckMarks(){
    int i;

    for(i = 0; i < settings.count(); i++){
        settings.at(i)->setChecked(false);
    }
}

//---------------------------------------------------------------
//  retrieveOperatorInitials()
//  Presents the user with a dialog window that prompts them
//  to enter their initials.
//---------------------------------------------------------------
void MainWindow::retrieveOperatorInitials(){
    QString op=QInputDialog::getText(this,tr("Enter Initials"),tr("Please enter your initials (3 characters maximum)"),QLineEdit::Normal,tr("XXX"),nullptr);
    viewer->setOperator(op.toUpper());  //Set the operator in the viewer to upper case
}

//---------------------------------------------------------------
//  save()
//  Save the current marks in a file with the same name as the
//  sonar file but appending .txt to the end.  Overwrites any
//  existing file with the same name.
//---------------------------------------------------------------
bool MainWindow::save(){
    FILE* file;
    MarkList *marks = viewer->getMarkList();
    char *name;
    int i;
    QString newFileName = QString(fileName+".txt");
    QByteArray tempByteArray;

    if(!sonarData){
        QMessageBox::information(this,tr("No Open File"),tr("No file open, cannot save"),QMessageBox::Ok);
        return false;
    }
    tempByteArray = newFileName.toLocal8Bit();
    name = tempByteArray.data();

    if((file = fopen(name,"w"))==nullptr){
        QMessageBox::information( this, tr("Error saving mark file"), tr("Error opening marks file, no marks saved"), QMessageBox::Ok);
        return false;
    }
    fprintf(file,"Version = %3.1f\n",2.0);
    fprintf(file,"File Name = %s\n",fileName.toLocal8Bit().data());
    fprintf(file,"Total Number Of Marks = %i\n",marks->count());
    fprintf(file,"Total Time = %4.3f minutes\n",double(sonarData->getEndTime().toSecsSinceEpoch()-sonarData->getStartTime().toSecsSinceEpoch())/60.0);
    fprintf(file,"Date = %s\n",sonarData->getStartTime().toString(tr("MM/dd/yyyy")).toLocal8Bit().data());
    fprintf(file,"Start Time = %s\n\n",sonarData->getStartTime().toString(tr("hh:mm:ss")).toLocal8Bit().data());
    fprintf(file,"Sample\tPing\tTime\tRange\tAmplitude\tXAngle\tYAngle\tDirection\tLength\tArea\tOperator\n");
    for(i = 0; i < marks->count(); i++){
        Mark *mark = marks->get(i);
        fprintf(file,"%i\t%i\t%6.3f\t%6.2f\t%6.3f\t%5.2f\t%5.2f\t%5.3f\t%6.3f\t%6.2f\t%s\n",mark->sample,mark->pingNumber,double(mark->time),double(mark->range),double(mark->amplitude),double(mark->xangle),
                double(mark->yangle),double(mark->direction),double(mark->length),double(mark->area),mark->op);
    }
    fclose(file);
    viewer->setHasChanged(false);
    return true;
}

//---------------------------------------------------------------
//  saveSettings()
//  Saves the settings to a text file
//---------------------------------------------------------------
void MainWindow::saveSettings(){
    this->writeSettings();
}

//---------------------------------------------------------------
//  saveSettingsAs()
//  Prompts user for a new file name for the current settings
//  and saves the settings.  Updates the name of the last used
//  setting to this.
//---------------------------------------------------------------
void MainWindow::saveSettingsAs(){
    QString saveFile;
    QFileInfo directory(configName);

    saveFile = QFileDialog::getSaveFileName(this,tr("Save Current Setting As"),directory.absolutePath(),tr("Setting Files (*.cfg)"));
    if(saveFile.compare("") != 0){
        configName = saveFile;
        this->writeSettings();
    }
}

//---------------------------------------------------------------
//  scrollToSelection()
//  Triggered when user selects marks in the marks dialog window
//---------------------------------------------------------------
void MainWindow::scrollToSelection(QModelIndexList selection){
    if(selection.count()>0){
        QScrollBar *scrollBar;
        Mark *m = viewer->getMarkList()->get(selection.at(0).row());
        float position = float(m->pingNumber)*settingsDialog->getTimeScaler();// Puts the position at the top of the screen
        float winHeight = 0;

        if(ui->actionRotate->isChecked()){
            winHeight = float(ui->scrollArea->size().width());
            scrollBar = ui->scrollArea->horizontalScrollBar();
        }
        else{
            winHeight = float(ui->scrollArea->size().height());
            scrollBar = ui->scrollArea->verticalScrollBar();
        }
        position = position-winHeight/2;
        scrollBar->setSliderPosition(int(position));
    }
}

//---------------------------------------------------------------
//  selectColor()
//  Slot that responds when color action is selected.  Deselects
//  all other color actions, then sets this as the current color.
//---------------------------------------------------------------
void MainWindow::selectColor(ColorAction *c){
    this->removeColorCheckMarks();
    c->setChecked(true);
    setColorMaps();
    this->getCurrentSetting()->getSetting()->colorIndex = this->getCurrentColorIndex();
}

//---------------------------------------------------------------
//  selectSetting()
//  This slot responds when a setting is selected.  First it
//  removes all check marks, then it checks the selected setting.
//  Then it changes the settings.
//---------------------------------------------------------------
void MainWindow::selectSetting(SettingAction* s){
    removeSettingCheckMarks();
    s->setChecked(true);
    setSettings();
}

//---------------------------------------------------------------
//  setAverageFrames()
//  Responds to menu action and sets the average frames flag
//  in both the video window and the current setting.
//---------------------------------------------------------------
void MainWindow::setAverageFrames(bool value){
    this->getCurrentSetting()->getSetting()->averageFrames = value;
    didsonWindow->averageFrames(value);
}

//---------------------------------------------------------------
//  setColorByAngle()
//  Sets whether echogram is colored by angle or amplitude.
//---------------------------------------------------------------
void MainWindow::setColorByAngle(){
    this->getCurrentSetting()->getSetting()->showAngles = ui->actionColor_By_Angle->isChecked();
    viewer->setDisplayAngles(ui->actionColor_By_Angle->isChecked());
    if(ui->actionColor_By_Angle->isChecked()){
        ui->legend->setUnits(QString(QChar(176)));
    }
    else if(this->getCurrentSetting()->getSetting()->useVoltage==true){
        ui->legend->setUnits(tr("v"));
    }
    else{
        ui->legend->setUnits(tr("dB"));
    }
    applySettings();
}

//---------------------------------------------------------------
//  setColorMaps()
//  Sets the color maps in the echogram and legend based on
//  current settings.
//---------------------------------------------------------------
void MainWindow::setColorMaps(){
    viewer->setColorMap(this->getCurrentColor()->getMap());
    ui->legend->setColorMap(this->getCurrentColor()->getMap());
    didsonWindow->setColorMap(this->getCurrentColor()->getMap());
}

void MainWindow::setDisplayLengths(){
    this->getCurrentSetting()->getSetting()->displayLengths = ui->actionDisplay_Lengths->isChecked();
    viewer->setDisplayLengths(ui->actionDisplay_Lengths->isChecked());
}

//---------------------------------------------------------------
//  setFlip()
//  Flips the side at which range = 0
//---------------------------------------------------------------
void MainWindow::setFlip(){
    sonarData->setFlip(ui->actionFlip->isChecked());
    viewer->setFlip(ui->actionFlip->isChecked());
}

//---------------------------------------------------------------
//  setRangeTime()
//  Sets the time and range of the mouse location and displays it
//  in the status bar.
//---------------------------------------------------------------
void MainWindow::setRangeTime(float s,float p){
    float range = float(int(100*sonarData->getRange(int(s))))/100.0f;
    float time = float(int(100*sonarData->getTime(int(p))))/100.0f;
    float volt = float(int(1000*sonarData->getVoltage(int(s),int(p))))/1000.0f;
    float decibel = float(int(100*sonarData->getDecibel(int(s),int(p))))/100.0f;
    float horizontal = float(int(100*sonarData->getHorizontalAngle(int(s),int(p))))/100.0f;
    float vertical = float(int(100*sonarData->getVerticalAngle(int(s),int(p))))/100.0f;
    QString timeString = sonarData->getStartTime().addSecs(qint64(time*60.0f)).toString(QString("hh:mm:ss"));

    QString newText = tr("Range %1m  Ping %2 Time %3  Voltage %4v  Decibel %5dB  Horizontal %6deg  Vertical %7deg")
                      .arg(double(range)).arg(double(p)).arg(timeString).arg(double(volt)).arg(double(decibel)).arg(double(horizontal)).arg(double(vertical));
    rangeTimeLabel->setText(newText);
}

//---------------------------------------------------------------
//  setRemoveBackground()
//  Responds to menu selection.  Changes flag in the current setting
//  and then sets the flag in the echogram viewer.
//---------------------------------------------------------------
void MainWindow::setRemoveBackground(bool value){
    this->getCurrentSetting()->getSetting()->removeBackground = value;
    viewer->setFilterBackground(value);
}

//---------------------------------------------------------------
//  setRemoveVideoBackground()
//  Responds to menu selection.  Changes the flag in the current
//  setting and then sets the flag in the video window.
//---------------------------------------------------------------
void MainWindow::setRemoveVideoBackground(bool value){
    this->getCurrentSetting()->getSetting()->videoRemoveBackground = value;
    didsonWindow->setRemoveBackground(value);
}

//---------------------------------------------------------------
//  setRotate()
//  Sets the rotation of the echogram
//---------------------------------------------------------------
void MainWindow::setRotate(){
    this->getCurrentSetting()->getSetting()->echoRotate = ui->actionRotate->isChecked();
    viewer->setRotate(ui->actionRotate->isChecked());
    if(sonarData){
        ui->horizontalRuler->setLocation(0);
        ui->verticalRuler->setLocation(0);
        if(!ui->actionRotate->isChecked()){
            ui->horizontalRuler->setZeroValue(sonarData->getMinRange());
            ui->horizontalRuler->setValuePerPixel((sonarData->getMaxRange()-sonarData->getMinRange())/(float(sonarData->getNumberOfSamples())*settingsDialog->getRangeScaler()));
            ui->horizontalRuler->setLocationScaler(settingsDialog->getRangeScaler());
            ui->horizontalRuler->setUnitLabel(tr("meters"));
            ui->horizontalRuler->setDisplayTime(false);
            //ui->verticalRuler->setValuePerPixel(((float(sonarData->getEndTime().toSecsSinceEpoch())-float(sonarData->getStartTime().toSecsSinceEpoch()))/60.0f)/float(sonarData->getNumberOfPings()-1)*settingsDialog->getTimeScaler());
            if(sonarData->getNumberOfPings()>1){
                ui->verticalRuler->setValuePerPixel((float(sonarData->getStartTime().msecsTo(sonarData->getEndTime()))/60000.0f)/float(sonarData->getNumberOfPings()-1)/settingsDialog->getTimeScaler());
            }
            ui->verticalRuler->setZeroValue(0);
            ui->verticalRuler->setLocationScaler(settingsDialog->getTimeScaler());
            ui->verticalRuler->setStartTime(sonarData->getStartTime());
            ui->verticalRuler->setUnitLabel(tr("time"));
            ui->verticalRuler->setDisplayTime(true);
        }
        else{
            ui->verticalRuler->setZeroValue(sonarData->getMinRange());
            ui->verticalRuler->setValuePerPixel((sonarData->getMaxRange()-sonarData->getMinRange())/(float(sonarData->getNumberOfSamples())*settingsDialog->getRangeScaler()));
            ui->verticalRuler->setLocationScaler(settingsDialog->getRangeScaler());
            ui->verticalRuler->setUnitLabel(tr("meters"));
            ui->verticalRuler->setDisplayTime(false);
            //ui->horizontalRuler->setValuePerPixel(((float(sonarData->getEndTime().toSecsSinceEpoch())-float(sonarData->getStartTime().toSecsSinceEpoch()))/60.0f)/float(sonarData->getNumberOfPings()-1)*settingsDialog->getTimeScaler());
            if(sonarData->getNumberOfPings()>1){
                ui->horizontalRuler->setValuePerPixel((float(sonarData->getStartTime().msecsTo(sonarData->getEndTime()))/60000.0f)/float(sonarData->getNumberOfPings()-1)/settingsDialog->getTimeScaler());
            }
            ui->horizontalRuler->setZeroValue(0);
            ui->horizontalRuler->setLocationScaler(settingsDialog->getTimeScaler());
            ui->horizontalRuler->setStartTime(sonarData->getStartTime());
            ui->horizontalRuler->setUnitLabel(tr("time"));
            ui->horizontalRuler->setDisplayTime(true);
        }
    }
}

//---------------------------------------------------------------
//  setSettings()
//  Sets the viewer and legend settings for threshold ranges
//  and view scalers.
//---------------------------------------------------------------
void MainWindow::setSettings(){
    Setting *setting = this->getCurrentSetting()->getSetting();

    settingsDialog->setBackgroundColor(QColor(setting->angleBackgroundRed,setting->angleBackgroundGreen,setting->angleBackgroundBlue,255));
    settingsDialog->setUpstreamColor(QColor(setting->upstreamRed,setting->upstreamGreen,setting->upstreamBlue,255));
    settingsDialog->setDownstreamColor(QColor(setting->downstreamRed,setting->downstreamGreen,setting->downstreamBlue,255));
    settingsDialog->setBackground(QColor(setting->backgroundRed,setting->backgroundGreen,setting->backgroundBlue,255));
    settingsDialog->setLowColor(QColor(setting->lowerRed,setting->lowerGreen,setting->lowerBlue,255));
    settingsDialog->setMidColor(QColor(setting->midRed,setting->midGreen,setting->midBlue,255));
    settingsDialog->setUpperColor(QColor(setting->upperRed,setting->upperGreen,setting->upperBlue,255));
    settingsDialog->setPositionColor(QColor(setting->positionRed,setting->positionGreen,setting->positionBlue,255));
    settingsDialog->setLowerThreshold(float(setting->echoLowerThreshold));
    settingsDialog->setUpperThreshold(float(setting->echoUpperThreshold));
    settingsDialog->setNumberOfPingsToAverage(setting->numberToAverage);
    settingsDialog->setAlpha(setting->alpha);
    settingsDialog->setTVG(setting->tvg);
    settingsDialog->setRangeScaler(setting->rScaler);
    settingsDialog->setTimeScaler(setting->tScaler);
    settingsDialog->setGamma(setting->gamma);
    settingsDialog->setContrast(setting->contrast);
    settingsDialog->setCutoff(setting->cutoff);
    settingsDialog->setVideoCutoff(setting->videoCutoff);
    settingsDialog->setDisplayTransparency(setting->useTransparency);
    settingsDialog->setUseVerticalAngle(setting->useVertical);
    settingsDialog->setDidsonCorrection(setting->sonarEqnAdjustment);
    settingsDialog->setUseMaximumBeam(setting->useMaximum);
    settingsDialog->setNumberOfCenterBeams(setting->numberOfCenterBeams);
    settingsDialog->setRangeOffset(setting->rangeOffset);
    settingsDialog->setSideScanCorrection(setting->sideScanCorrection);
    settingsDialog->setStarboard(setting->starboardShore);
    settingsDialog->setDisplayHighFrequency(setting->displayHighFrequency);
    settingsDialog->setDisplayLowFrequency(setting->displayLowFrequency);
    settingsDialog->setUseVoltage(setting->useVoltage);
    settingsDialog->setMaxVoltage(setting->maxVoltage);
    settingsDialog->setMinVoltage(setting->minVoltage);
    settingsDialog->setNoFilter(true);
    settingsDialog->setGaussian(setting->convolveFilter);
    settingsDialog->setLowpass(setting->lowpassFilter);
    settingsDialog->setMedian(setting->medianFilter);
    settingsDialog->setMinimumNumberPixels(setting->minimumNumberPixels);
    settingsDialog->setUseABTracker(setting->useABTracker);
    settingsDialog->setABParameters(setting->abparameters);
    settingsDialog->setMinRange(setting->minRange);
    settingsDialog->setMaxRange(setting->maxRange);
    settingsDialog->setReverseAngle(setting->reverseAngle);
    didsonWindow->changeLowerThreshold(setting->vidLowerThreshold);
    didsonWindow->changeUpperThreshold(setting->vidUpperThreshold);
    ui->actionRotate->setChecked(setting->echoRotate);
    ui->actionRemove_Background->setChecked(setting->removeBackground);
    ui->actionColor_By_Angle->setChecked(setting->showAngles);
    ui->actionReverse->setChecked(setting->videoReverse);
    ui->actionFlip_2->setChecked(setting->videoFlip);
    ui->actionRemove_Background_2->setChecked(setting->videoRemoveBackground);
    ui->actionSmooth_Zoomed_Image->setChecked(setting->smoothZoom);
    ui->actionAverage_Frames->setChecked(setting->averageFrames);
    ui->actionDisplay_Lengths->setChecked(setting->displayLengths);
    didsonWindow->setReverse(setting->videoReverse);
    didsonWindow->setFlip(setting->videoFlip);
    didsonWindow->setRemoveBackground(setting->videoRemoveBackground);
    didsonWindow->setBackgroundCutoff(setting->videoCutoff);
    didsonWindow->averageFrames(setting->averageFrames);
    zoomWindow->setSmoothImage(setting->smoothZoom);
    setColorByAngle();
    setRotate();
    viewer->setFilterBackground(setting->removeBackground);
    viewer->setDisplayLengths(setting->displayLengths);
    this->removeColorCheckMarks();
    colors.at(setting->colorIndex)->setChecked(true);
    this->setColorMaps();
    applySettings();
}

//---------------------------------------------------------------
//  setSmoothZoom()
//  Sets the smoothZoom flag in both the current setting and
//  the zoom window.
//---------------------------------------------------------------
void MainWindow::setSmoothZoom(bool value){
    this->getCurrentSetting()->getSetting()->smoothZoom = value;
    zoomWindow->setSmoothImage(value);
}

//---------------------------------------------------------------
//setVideoReverse()
//Slot called when reverse video action initated to change
//the value in the current setting.
//---------------------------------------------------------------
void MainWindow::setVideoReverse(bool value){
    this->getCurrentSetting()->getSetting()->videoReverse = value;
}

//---------------------------------------------------------------
//setVideoFlip()
//Slot called when flip video action initated to change
//the value in the current setting.
//---------------------------------------------------------------
void MainWindow::setVideoFlip(bool value){
    this->getCurrentSetting()->getSetting()->videoFlip = value;
}

//---------------------------------------------------------------
//  setWindowLocation()
//  Sets the location of the window on the screen, check to make
//  sure its within the bounds of the screen it is on, then
//  reposition if necessary.  There may still be issues if the
//  displays are positioned vertically instead of horizontally
//---------------------------------------------------------------
void MainWindow::setWindowLocation(QWidget *window,QRect location){
    QRect screenRect = QRect(desktop().x(),desktop().y(),desktop().width(),desktop().height());
    window->setGeometry(location);
    QRect available = desktop();

    //qDebug() << "Setting location of window:" << window->windowTitle();
    //qDebug() << "Saved settings are: x="<<location.x() << "y="<<location.y() << "w="<<location.width() << "h="<<location.height();
    //qDebug() << "Available size: x="<<available.x() << "y="<<available.y() << "w="<<available.width() << "h="<<available.height();

    //  Check to see if window is within bounds of it's screen
    if((location.x() > available.width()) || ((location.x()+location.width()) < available.x()) || (location.y() > available.height()) || ((location.y()+location.height())>available.height())){
        int x = location.x();
        int y = location.y();
        int w = location.width();
        int h = location.height();

        if(location.width() > available.width()) {w = available.width();}
        if(location.height() > available.height()) {h = available.height();}
        if((location.x() > screenRect.width()) || (location.x() < screenRect.x())) {x = available.x();}
        if((location.y()+h) > available.height()) {y = available.y();}

        window->setGeometry(x,y,w,h);
    }
}

void MainWindow::setUpdateEntireScreen(bool value){
    viewer->setUpdateEntireScreen(value);
}
//---------------------------------------------------------------
//  setupActions()
//  Sets the actions to the appropriate slots.
//---------------------------------------------------------------
void MainWindow::setupActions(){
    connect(ui->action_Quit, SIGNAL(triggered()), this, SLOT(quit()));
    connect(ui->actionOpen, SIGNAL(triggered()), this, SLOT(open()));                       //Open new file action
    connect(ui->actionSave, SIGNAL(triggered()), this, SLOT(save()));                       //Saves the current marks
    connect(ui->actionAbout, SIGNAL(triggered()),this, SLOT(about()));                      //Show the about dialog window
    connect(ui->actionSettings, SIGNAL(triggered()), this, SLOT(changeSettings()));         //Open the settings dialogs
    connect(viewer,SIGNAL(locationChanged(float,float)),this,SLOT(setRangeTime(float,float)));
    connect(ui->actionRotate, SIGNAL(triggered()), this, SLOT(setRotate()));                //Change rotation
    connect(ui->actionFlip, SIGNAL(triggered()), this, SLOT(setFlip()));                    //Change flip
    connect(ui->actionColor_By_Angle, SIGNAL(triggered()), this, SLOT(setColorByAngle()));  //Change coloration by angle
    connect(ui->actionMarks,SIGNAL(triggered()), this, SLOT(showMarks()));                  //Display marks dialog box
    connect(viewer, SIGNAL(markDataChanged()), marksDialog, SLOT(dataChanged()));           //Lets marks dialog know there has been a change
    connect(ui->actionZoom_Window, SIGNAL(triggered()),this, SLOT(showZoomWindow()));       //Display zoom window
    connect(viewer, SIGNAL(locationChanged(QImage*)), zoomWindow, SLOT(setImage(QImage*))); //Connect Echogram to zoom window
    connect(didsonWindow, SIGNAL(locationChanged(QImage*)), zoomWindow, SLOT(setImage(QImage*)));
    connect(settingsDialog, SIGNAL(applySettings()), this, SLOT(applySettings()));
    connect(ui->actionFlip_2, SIGNAL(toggled(bool)), didsonWindow, SLOT(setFlip(bool)));
    connect(ui->actionReverse, SIGNAL(toggled(bool)), didsonWindow, SLOT(setReverse(bool)));
    connect(viewer, SIGNAL(locationChanged(float,float)),didsonWindow, SLOT(echogramLocation(float,float)));
    connect(ui->actionFreeze_Video, SIGNAL(toggled(bool)), didsonWindow, SLOT(setFreeze(bool)));
    connect(viewer, SIGNAL(updateGeometry(int,int)), ui->horizontalRuler, SLOT(changeOffset(int,int)));
    connect(viewer, SIGNAL(updateGeometry(int,int)), ui->verticalRuler, SLOT(changeOffset(int,int)));
    connect(ui->actionRemove_Background, SIGNAL(triggered(bool)), this, SLOT(setRemoveBackground(bool)));
    connect(didsonWindow, SIGNAL(changeLocation(int)), this, SLOT(changeLocation(int)));
    connect(viewer, SIGNAL(locationChanged(float,float)), this, SLOT(changeLocation(float,float)));
    connect(viewer, SIGNAL(locationChanged(float,float)), this, SLOT(changePingStats()));
    connect(ui->actionAdd_Setting, SIGNAL(triggered()), this, SLOT(addSetting()));
    connect(ui->actionRemove_Setting, SIGNAL(triggered()), this, SLOT(removeSetting()));
    connect(ui->actionSave_Settings, SIGNAL(triggered()), this, SLOT(saveSettings()));
    connect(didsonWindow,SIGNAL(lowerThresholdChanged(int)), this, SLOT(changeVideoLowerThreshold(int)));
    connect(didsonWindow, SIGNAL(upperThresholdChanged(int)), this, SLOT(changeVideoUpperThreshold(int)));
    connect(ui->actionAverage_Frames, SIGNAL(toggled(bool)), this, SLOT(setAverageFrames(bool)));
    connect(ui->actionFlip_2, SIGNAL(toggled(bool)), this, SLOT(setVideoFlip(bool)));
    connect(ui->actionReverse, SIGNAL(toggled(bool)), this, SLOT(setVideoReverse(bool)));
    connect(marksDialog, SIGNAL(selectionChanged(QModelIndexList)), viewer, SLOT(setSelection(QModelIndexList)));
    connect(marksDialog,SIGNAL(selectionChanged(QModelIndexList)), this, SLOT(scrollToSelection(QModelIndexList)));
    connect(viewer, SIGNAL(marksSelected(QList<int>)), marksDialog, SLOT(changeSelection(QList<int>)));
    connect(marksDialog, SIGNAL(deleteSelection()), viewer, SLOT(deleteMarks()));
    connect(didsonWindow, SIGNAL(newMark(Mark*)), viewer, SLOT(addMark(Mark*)));
    connect(ui->actionShow, SIGNAL(triggered()), this, SLOT(showVideo()));
    connect(ui->actionSmooth_Zoomed_Image, SIGNAL(triggered(bool)), this, SLOT(setSmoothZoom(bool)));
    connect(ui->actionRemove_Background_2, SIGNAL(triggered(bool)), this, SLOT(setRemoveVideoBackground(bool)));
    connect(ui->actionShow_Configuration,SIGNAL(triggered()), this, SLOT(showConfiguration()));
    connect(ui->actionO_Scope, SIGNAL(triggered()), this, SLOT(showOScope()));
    connect(ui->actionX_Range_Plot, SIGNAL(triggered()), this, SLOT(showXRange()));
    connect(ui->actionXY_Plot, SIGNAL(triggered()), this, SLOT(showXY()));
    connect(ui->actionY_Range_Plot, SIGNAL(triggered()), this, SLOT(showYRange()));
    connect(ui->actionExport_Echogram,SIGNAL(triggered()), this, SLOT(exportEchogram()));
    connect(ui->actionAuto_Mark,SIGNAL(triggered()),this,SLOT(autoMark()));
    connect(ui->actionDisplay_Marks,SIGNAL(toggled(bool)),viewer,SLOT(setDisplayMarks(bool)));
    connect(ui->actionDisplay_Traces,SIGNAL(toggled(bool)),viewer,SLOT(setDisplayTraces(bool)));
    connect(ui->actionBatch_Mark,SIGNAL(triggered()),this,SLOT(batchTrack()));
    connect(ui->actionNext_File,SIGNAL(triggered()),this,SLOT(nextFile()));
    connect(ui->actionPrevious_File,SIGNAL(triggered()),this,SLOT(previousFile()));
    connect(ui->actionExportData,SIGNAL(triggered()),this,SLOT(exportData()));
    connect(ui->actionDisplay_Lengths,SIGNAL(triggered()),this,SLOT(setDisplayLengths()));
    connect(ui->actionSave_Configuration_As,SIGNAL(triggered()),this,SLOT(saveSettingsAs()));
    connect(ui->actionLoad_Configuration, SIGNAL(triggered()), this, SLOT(openSetting()));
    connect(ui->actionExportSamples,SIGNAL(triggered()),this,SLOT(exportSamples()));
    connect(ui->actionUpdate_Entire_Screen,SIGNAL(toggled(bool)),this,SLOT(setUpdateEntireScreen(bool)));
    connect(ui->actionLoad_Fisheye, SIGNAL(triggered()),this, SLOT(loadFisheye()));
}

//---------------------------------------------------------------
//  showConfiguration()
//  Makes the configuration window visible and brings it
//  to the front.
//---------------------------------------------------------------
void MainWindow::showConfiguration(){
    configWindow->show();
    configWindow->raise();
    configWindow->activateWindow();
}

//---------------------------------------------------------------
//  showMarks()
//  Displays the marks dialog window
//---------------------------------------------------------------
void MainWindow::showMarks(){
    marksDialog->show();
    marksDialog->raise();
    marksDialog->activateWindow();
}

//---------------------------------------------------------------
//  showOScope()
//  Displays the o-scope window
//---------------------------------------------------------------
void MainWindow::showOScope(){
    oScopeWindow->show();
    oScopeWindow->raise();
    oScopeWindow->activateWindow();
}

//---------------------------------------------------------------
//  showVideo()
//  Set video window to visible if the data type is DIDSON.
//---------------------------------------------------------------
void MainWindow::showVideo(){
    if(dynamic_cast<DIDSONData*>(sonarData)){
        didsonWindow->show();
        didsonWindow->raise();
    }
}

//---------------------------------------------------------------
//  showXRange()
//  Displays the X/Range plot window.
//---------------------------------------------------------------
void MainWindow::showXRange(){
    xRangeWindow->show();
    xRangeWindow->raise();
    xRangeWindow->activateWindow();
}

//---------------------------------------------------------------
//  showXY()
//  Displays the XY plot window.
//---------------------------------------------------------------
void MainWindow::showXY(){
    XYWindow->show();
    XYWindow->raise();
    XYWindow->activateWindow();
}

//---------------------------------------------------------------
//  showYRange()
//  Displays the Y/Range plot window.
//---------------------------------------------------------------
void MainWindow::showYRange(){
    yRangeWindow->show();
    yRangeWindow->raise();
    yRangeWindow->activateWindow();
}

//---------------------------------------------------------------
//  showZoomWindow()
//  Displays and brings the zoom window to the front.
//---------------------------------------------------------------
void MainWindow::showZoomWindow(){
    zoomWindow->show();
    zoomWindow->raise();
    zoomWindow->activateWindow();
}


//---------------------------------------------------------------
//  writeSettings()
//  Saves the current settings to the file "Settings.cfg" located
//  in the same directory as the application.
//---------------------------------------------------------------
void MainWindow::writeSettings(){
    FILE *file;
    int i;
    QByteArray tempByteArray = configName.toLocal8Bit();
    char *name = tempByteArray.data();
    bool successful = false;

    if((file=fopen(name,"w"))){
        fprintf(file,"Echotastic Configuration:%2.2f\n",2.0);
        fprintf(file,"Number of Settings:%i\n",int(settings.count()));
        fprintf(file,"Echogram Window x=%i y=%i w=%i h=%i\n",this->geometry().x(),this->geometry().y(),this->geometry().width(),this->geometry().height());
        fprintf(file,"DIDSON Window x=%i y=%i w=%i h=%i\n",didsonWindow->geometry().x(),didsonWindow->geometry().y(),didsonWindow->geometry().width(),didsonWindow->geometry().height());
        fprintf(file,"Zoom Window x=%i y=%i w=%i h=%i\n",zoomWindow->geometry().x(),zoomWindow->geometry().y(),zoomWindow->geometry().width(),zoomWindow->geometry().height());
        fprintf(file,"Marks Dialog x=%i y=%i w=%i h=%i\n",marksDialog->geometry().x(),marksDialog->geometry().y(),marksDialog->geometry().width(),marksDialog->geometry().height());
        fprintf(file,"YZ Window x=%i y=%i w=%i h=%i\n",yRangeWindow->geometry().x(),yRangeWindow->geometry().y(),yRangeWindow->geometry().width(),yRangeWindow->geometry().height());
        fprintf(file,"XZ x=%i y=%i w=%i h=%i\n",xRangeWindow->geometry().x(),xRangeWindow->geometry().y(),xRangeWindow->geometry().width(),xRangeWindow->geometry().height());
        fprintf(file,"OScope x=%i y=%i w=%i h=%i\n",oScopeWindow->geometry().x(),oScopeWindow->geometry().y(),oScopeWindow->geometry().width(),oScopeWindow->geometry().height());
        fprintf(file,"XY x=%i y=%i w=%i h=%i\n",XYWindow->geometry().x(),XYWindow->geometry().y(),XYWindow->geometry().width(),XYWindow->geometry().height());
        fprintf(file,"Configuration Window x=%i y=%i w=%i h=%i\n",configWindow->geometry().x(),configWindow->geometry().y(),configWindow->geometry().width(),configWindow->geometry().height());
        fprintf(file,"Show Video:%i\n",didsonWindow->isVisible());
        fprintf(file,"Show Marks:%i\n",marksDialog->isVisible());
        fprintf(file,"Show Zoom:%i\n",zoomWindow->isVisible());
        fprintf(file,"Show YZ:%i\n",yRangeWindow->isVisible());
        fprintf(file,"Show XZ:%i\n",xRangeWindow->isVisible());
        fprintf(file,"Show AZ:%i\n",oScopeWindow->isVisible());
        fprintf(file,"Show XY:%i\n",XYWindow->isVisible());
        fprintf(file,"Show Configuration:%i\n",configWindow->isVisible());
        fprintf(file,"Update Entire Screen:%i\n",ui->actionUpdate_Entire_Screen->isChecked());
        for(i = 0; i < settings.count(); i++){
            settings.at(i)->getSetting()->writeSetting(file);       //Write individual strata settings
        }
        fclose(file);
        successful = true;
    }
    else{
        QMessageBox::information( this, tr("Error saving settings"), tr("Error opening settings file, settings were not saved"), QMessageBox::Ok);
        return;
    }
    if(successful){
        if((file = fopen("Last Setting.txt","w"))){
            fputs(name,file);
            fclose(file);
        }        
    }
}
