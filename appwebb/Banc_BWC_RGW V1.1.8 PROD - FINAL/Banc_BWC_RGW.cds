<?xml version="1.0" encoding="UTF-8"?>
<distribution version="20.0.0" name="Banc_BWC_RGW" type="MSI">
	<prebuild>
		<workingdir>workspacedir</workingdir>
		<actions></actions></prebuild>
	<postbuild>
		<workingdir>workspacedir</workingdir>
		<actions></actions></postbuild>
	<msi GUID="{0852F148-C599-4A44-82EA-D3A0CFBFD302}">
		<general appName="Banc_BWC_RGW" outputLocation="c:\RGW BUILD" outputLocationWithVars="c:\RGW BUILD" upgradeBehavior="2" autoIncrement="true" version="1.0.0">
			<arp company="" companyURL="" supportURL="" contact="" phone="" comments=""/>
			<summary title="" subject="" keyWords="" comments="" author=""/></general>
		<userinterface language="English" showPaths="true" showRuntimeOnly="true" readMe="" license="">
			<dlgstrings welcomeTitle="Banc_BWC_RGW" welcomeText=""/></userinterface>
		<dirs appDirID="100">
			<installDir name="Banc_BWC_RGW" dirID="100" parentID="2" isMSIDir="false" visible="true" unlock="false"/>
			<installDir name="Ihm" dirID="101" parentID="100" isMSIDir="false" visible="true" unlock="false"/>
			<installDir name="Banc_BWC_RGW" dirID="102" parentID="7" isMSIDir="false" visible="true" unlock="false"/>
			<installDir name="Logs PostgreSQL" dirID="103" parentID="101" isMSIDir="false" visible="true" unlock="false"/>
			<installDir name="[Start&gt;&gt;Programs]" dirID="7" parentID="-1" isMSIDir="true" visible="true" unlock="false"/>
			<installDir name="[Program Files]" dirID="2" parentID="-1" isMSIDir="true" visible="true" unlock="false"/></dirs>
		<files>
			<simpleFile fileID="0" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-10-26.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="1" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-10-25.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="2" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2021-03-15.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="3" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-11-01.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="4" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ping.bat" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="5" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\SC.TracaCom.Common.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="6" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Configuration_SAPME.ini" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="7" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\log4net.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="8" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\app.exe" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="9" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\BD32.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="10" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\BancBWC_V1.0.6.exe" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="11" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\configbase.txt" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="12" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\SCProduction.c" relSourcePath="SCProduction.c" relSourceBase="0" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="13" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\fichier_INI.ini" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="14" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Messages_EN.txt" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="15" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Oracle.ManagedDataAccess.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="16" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\RS232.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="17" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\deleteFiles.bat" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="18" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Messages.txt" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="19" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\SCProduction.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="20" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Npgsql.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="21" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\IRTransDLL.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="22" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Mono.Security.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="23" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Oracle.DataAccess.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="24" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\syslog.txt" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="25" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\System.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="26" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Core.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="27" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\SC.TracaCom.Impression.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="28" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\IhmBWC.uir" relSourcePath="Ihm\IhmBWC.uir" relSourceBase="0" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="29" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logo_Sagemcom_140x18.JPG" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="30" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Papirus.ico" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="31" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\IhmBWC~cvi150842.uir" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="32" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-10-05.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="33" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-21.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="34" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Sag.PNG" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="35" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\R553353dcf5d98841970e95a6d1af0741 (1).jpg" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="36" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\depannage.PNG" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="37" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\app.py" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="38" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\R553353dcf5d98841970e95a6d1af0741 (1).ico" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="39" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\SCProductionV1.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="40" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Fond_Sagem_449x130.JPG" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="41" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\IhmNFT.uir" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="42" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Retest.PNG" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="43" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Fond_Sagemcom.JPG" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="44" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-08-22.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="45" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-10-28.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="46" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-27.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="47" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Sagem1.jpg" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="48" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\TracaCom.dll" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="49" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\IhmBWC.h" relSourcePath="Ihm\IhmBWC.h" relSourceBase="0" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="50" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\téléchargement.png" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="51" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\IhmNFT.h" targetDir="101" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="52" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\M393VF_CAB-HF-3_DE_BRCM72180_WIFI_11ax_non_MPS_ICP_20240508_1.0.0.2_DUT_1.txt" targetDir="100" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="53" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-06-17.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="54" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2021-04-07.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="55" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-06-29.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="56" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2021-01-22.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="57" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-05-28.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="58" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-05-26.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="59" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-06-18.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="60" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-06-03.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="61" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-22.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="62" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-05-12.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="63" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-08-31.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="64" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-10-02.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="65" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-08-23.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="66" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-06-25.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="67" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-05-14.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="68" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-06.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="69" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-08-25.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="70" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-09-30.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="71" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-05.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="72" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-10-05.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="73" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2019-11-29.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="74" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-04-23.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="75" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-08-29.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="76" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-06-26.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="77" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2019-10-23.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="78" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-01.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="79" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2021-03-23.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="80" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-10-19.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="81" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-10-11.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="82" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2019-12-28.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="83" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2019-10-24.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="84" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2019-12-20.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="85" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-06-15.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="86" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-08-24.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="87" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-09.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="88" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-15.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="89" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-02-24.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="90" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2019-10-31.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="91" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2019-12-26.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="92" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-23.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="93" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2019-12-27.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="94" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2019-10-29.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="95" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-26.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="96" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-02.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="97" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-16.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="98" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-09-07.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="99" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-08-30.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="100" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2020-05-29.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="101" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-08-26.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="102" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-10-27.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="103" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2021-04-09.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/>
			<simpleFile fileID="104" sourcePath="C:\Workspace.local\Banc_BWC_RGW V1.0.6\Ihm\Logs PostgreSQL\Erreurs PostgreSQL 2022-10-31.log" targetDir="103" readonly="false" hidden="false" system="false" regActiveX="false" runAfterInstallStyle="IMMEDIATELY_RESUME_INSTALL" cmdLineArgs="" runAfterInstall="false" uninstCmdLnArgs="" runUninst="false"/></files>
		<mergemodules/>
		<products>
			<product name="NI LabWindows/CVI Shared Runtime 2020 f2" UC="{80D3D303-75B9-4607-9312-E5FC68E5BFD2}" productID="{DE72BF5F-7980-4210-BE46-772981ED334C}" path="C:\ProgramData\National Instruments\MDF\ProductCache\" flavorID="_full_" flavorName="Full" verRestr="false" coreVer="20.2.49152">
				<cutSoftDeps/></product></products>
		<nonAutoSelectProducts>
			<productID>{DE72BF5F-7980-4210-BE46-772981ED334C}</productID></nonAutoSelectProducts>
		<runtimeEngine installToAppDir="false" activeXsup="false" analysis="true" cvirte="true" dotnetsup="true" instrsup="true" lowlevelsup="true" lvrt="true" netvarsup="true" rtutilsup="true">
			<hasSoftDeps/>
			<doNotAutoSelect>
			<component>activeXsup</component>
			<component>instrsup</component>
			<component>lowlevelsup</component>
			<component>lvrt</component>
			<component>rtutilsup</component>
			</doNotAutoSelect></runtimeEngine><sxsRuntimeEngine>
			<selected>true</selected>
			<doNotAutoSelect>false</doNotAutoSelect></sxsRuntimeEngine>
		<advanced mediaSize="650">
			<exeName>install.exe</exeName>
			<launchConditions>
				<condition>MINOS_WIN7_SP1</condition>
			</launchConditions>
			<includeConfigProducts>true</includeConfigProducts>
			<maxImportVisible>silent</maxImportVisible>
			<maxImportMode>merge</maxImportMode>
			<custMsgFlag>false</custMsgFlag>
			<custMsgPath>msgrte.txt</custMsgPath>
			<signExe>false</signExe>
			<certificate></certificate>
			<signTimeURL></signTimeURL>
			<signDescURL></signDescURL></advanced>
		<baselineProducts>
			<product name="NI LabWindows/CVI Shared Runtime 2020 f2" UC="{80D3D303-75B9-4607-9312-E5FC68E5BFD2}" productID="{DE72BF5F-7980-4210-BE46-772981ED334C}" path="(None)" flavorID="_full_" flavorName="Full" verRestr="false" coreVer="20.2.49152">
				<dependencies>
					<productID>{051F3121-713A-4862-8248-C605BC429A5D}</productID>
					<productID>{0B476064-821E-4BA8-A0A8-489ECDDAAD55}</productID>
					<productID>{195D8F29-2704-44BD-A978-57A0382327E5}</productID>
					<productID>{1F73A1D0-1409-4872-AC4E-D8D94665477D}</productID>
					<productID>{28B285EA-90C8-4C3A-94C0-B0196A3FEF07}</productID>
					<productID>{3F36AC37-CC28-4780-AF19-D80ACEDE0323}</productID>
					<productID>{41BDEA25-514E-4BDA-AC47-186E97C9D3F7}</productID>
					<productID>{43C6873A-8548-4944-AF22-8B1C3312A070}</productID>
					<productID>{5171AC65-DFA1-4E69-A250-7814C8F235D9}</productID>
					<productID>{539F08CF-F2FD-482C-A5ED-65FD2620789D}</productID>
					<productID>{5FB0DB89-4509-45C7-9EC4-03EC7243E1EF}</productID>
					<productID>{64ECB814-3A6A-4E48-9D2F-D6C2EDD725B7}</productID>
					<productID>{67CFC7DD-BF77-4D45-9AE9-742AA8658AE7}</productID>
					<productID>{71A3C9EA-E231-454D-9F2E-607B6018D9C6}</productID>
					<productID>{87749B2B-2175-4F7E-BE4C-FB13D0CCB0EF}</productID>
					<productID>{9905478F-5785-468A-A35A-D84325D61EB8}</productID>
					<productID>{A12FB799-41BF-4A9A-98F2-2FE4F333B718}</productID>
					<productID>{A5250560-F2D6-4275-9BCB-04FA5D3C3005}</productID>
					<productID>{A7BC6F18-28B4-4D26-9C6C-802B3A8DA0F8}</productID>
					<productID>{AFC999BB-F270-46EF-B748-AE755EC75322}</productID>
					<productID>{B524884D-C3AC-417A-939E-34A16118A14C}</productID>
					<productID>{C18DA001-CF46-48A5-8DDB-322EA6DBFB4F}</productID>
					<productID>{D8F71C3E-C0AE-4D69-920E-7D927C950A1A}</productID>
					<productID>{DBBADBDC-3356-4E17-8C90-8DE8845B28C1}</productID>
					<productID>{DCCB918E-584B-4FAF-BDA4-EF5A7B90C4C1}</productID>
					<productID>{DEDA7399-29FE-40A5-8B64-F630D40EF8C0}</productID>
					<productID>{DF24E0ED-2853-44FE-8B7E-319952738877}</productID>
					<productID>{E0DAF96D-BF67-46CD-87A7-45E7E12A8074}</productID>
					<productID>{EB6C9E35-CBA2-4C2B-8958-55EA6F0EA707}</productID>
					<productID>{EDEDDCAE-21E6-4A82-9B58-8E6337386685}</productID>
					<productID>{F1C2F404-9F1B-44F2-AFBD-08F3EF5291FD}</productID>
					<productID>{F2EEE63A-0DCA-41BF-A243-4E4C0DFA38A4}</productID>
					<productID>{FD58B244-C5D6-4842-8940-6F315FCF717F}</productID></dependencies></product>
			<product name="NI LabWindows/CVI Side-By-Side Runtime 2020 f1" UC="{7E4ADDFD-9FFB-4C37-8CEC-FEC9395C38F7}" productID="{C35FAD11-FC79-4FEC-A961-639B21367D73}" path="(None)" flavorID="_full_" flavorName="Full" verRestr="false" coreVer="20.1.49155">
				<dependencies>
					<productID>{051F3121-713A-4862-8248-C605BC429A5D}</productID>
					<productID>{0D22F8E4-086C-4836-8091-D46FE500C463}</productID>
					<productID>{1861267F-4109-4317-8FC2-7143B2B2135E}</productID>
					<productID>{1956734F-D50E-46B8-970C-B6826C48FF72}</productID>
					<productID>{195D8F29-2704-44BD-A978-57A0382327E5}</productID>
					<productID>{1F73A1D0-1409-4872-AC4E-D8D94665477D}</productID>
					<productID>{41BDEA25-514E-4BDA-AC47-186E97C9D3F7}</productID>
					<productID>{4FCA6CDA-7080-4672-91FE-83D90A9324EE}</productID>
					<productID>{5171AC65-DFA1-4E69-A250-7814C8F235D9}</productID>
					<productID>{5FB0DB89-4509-45C7-9EC4-03EC7243E1EF}</productID>
					<productID>{5FBBCE69-5C20-4C52-881D-0CCD8A4419A3}</productID>
					<productID>{64ECB814-3A6A-4E48-9D2F-D6C2EDD725B7}</productID>
					<productID>{67D37779-0192-487F-B306-730E1900B42B}</productID>
					<productID>{71A3C9EA-E231-454D-9F2E-607B6018D9C6}</productID>
					<productID>{72B66836-C0E3-4636-935A-664148B502C2}</productID>
					<productID>{87749B2B-2175-4F7E-BE4C-FB13D0CCB0EF}</productID>
					<productID>{A12FB799-41BF-4A9A-98F2-2FE4F333B718}</productID>
					<productID>{A5250560-F2D6-4275-9BCB-04FA5D3C3005}</productID>
					<productID>{AFC999BB-F270-46EF-B748-AE755EC75322}</productID>
					<productID>{B6EB7403-B407-441E-800F-4DCDEF772F81}</productID>
					<productID>{D0372445-91B2-47BA-BC6E-5AC55AA12028}</productID>
					<productID>{D6B32C2F-8858-4891-919D-DD54B3673956}</productID>
					<productID>{DBBADBDC-3356-4E17-8C90-8DE8845B28C1}</productID>
					<productID>{DF24E0ED-2853-44FE-8B7E-319952738877}</productID>
					<productID>{E0DAF96D-BF67-46CD-87A7-45E7E12A8074}</productID>
					<productID>{EA58F2B7-F3F0-43D7-8A9C-0B5DDFDD6874}</productID>
					<productID>{EB6C9E35-CBA2-4C2B-8958-55EA6F0EA707}</productID>
					<productID>{F1C2F404-9F1B-44F2-AFBD-08F3EF5291FD}</productID>
					<productID>{F2EEE63A-0DCA-41BF-A243-4E4C0DFA38A4}</productID>
					<productID>{F5F37752-3659-40EF-AC86-D1D287E670DA}</productID>
					<productID>{FD58B244-C5D6-4842-8940-6F315FCF717F}</productID></dependencies></product>
			<product name="NI LabWindows/CVI Side-By-Side Runtime (Current Version)" UC="{CF830703-BC3D-4feb-891F-6FF27153C204}" productID="{C35FAD11-FC79-4FEC-A961-639B21367D73}" path="(None)" flavorID="_full_" flavorName="Full" verRestr="false" coreVer="20.1.49155">
				<dependencies>
					<productID>{051F3121-713A-4862-8248-C605BC429A5D}</productID>
					<productID>{0D22F8E4-086C-4836-8091-D46FE500C463}</productID>
					<productID>{1861267F-4109-4317-8FC2-7143B2B2135E}</productID>
					<productID>{1956734F-D50E-46B8-970C-B6826C48FF72}</productID>
					<productID>{195D8F29-2704-44BD-A978-57A0382327E5}</productID>
					<productID>{1F73A1D0-1409-4872-AC4E-D8D94665477D}</productID>
					<productID>{41BDEA25-514E-4BDA-AC47-186E97C9D3F7}</productID>
					<productID>{4FCA6CDA-7080-4672-91FE-83D90A9324EE}</productID>
					<productID>{5171AC65-DFA1-4E69-A250-7814C8F235D9}</productID>
					<productID>{5FB0DB89-4509-45C7-9EC4-03EC7243E1EF}</productID>
					<productID>{5FBBCE69-5C20-4C52-881D-0CCD8A4419A3}</productID>
					<productID>{64ECB814-3A6A-4E48-9D2F-D6C2EDD725B7}</productID>
					<productID>{67D37779-0192-487F-B306-730E1900B42B}</productID>
					<productID>{71A3C9EA-E231-454D-9F2E-607B6018D9C6}</productID>
					<productID>{72B66836-C0E3-4636-935A-664148B502C2}</productID>
					<productID>{87749B2B-2175-4F7E-BE4C-FB13D0CCB0EF}</productID>
					<productID>{A12FB799-41BF-4A9A-98F2-2FE4F333B718}</productID>
					<productID>{A5250560-F2D6-4275-9BCB-04FA5D3C3005}</productID>
					<productID>{AFC999BB-F270-46EF-B748-AE755EC75322}</productID>
					<productID>{B6EB7403-B407-441E-800F-4DCDEF772F81}</productID>
					<productID>{D0372445-91B2-47BA-BC6E-5AC55AA12028}</productID>
					<productID>{D6B32C2F-8858-4891-919D-DD54B3673956}</productID>
					<productID>{DBBADBDC-3356-4E17-8C90-8DE8845B28C1}</productID>
					<productID>{DF24E0ED-2853-44FE-8B7E-319952738877}</productID>
					<productID>{E0DAF96D-BF67-46CD-87A7-45E7E12A8074}</productID>
					<productID>{EA58F2B7-F3F0-43D7-8A9C-0B5DDFDD6874}</productID>
					<productID>{EB6C9E35-CBA2-4C2B-8958-55EA6F0EA707}</productID>
					<productID>{F1C2F404-9F1B-44F2-AFBD-08F3EF5291FD}</productID>
					<productID>{F2EEE63A-0DCA-41BF-A243-4E4C0DFA38A4}</productID>
					<productID>{F5F37752-3659-40EF-AC86-D1D287E670DA}</productID>
					<productID>{FD58B244-C5D6-4842-8940-6F315FCF717F}</productID></dependencies></product></baselineProducts>
		<Projects NumProjects="1">
			<Project000 ProjectID="0" ProjectAbsolutePath="c:\Workspace.local\Banc_BWC_RGW V1.0.6\Banc_BWC_RGW.prj" ProjectRelativePath="Banc_BWC_RGW.prj"/></Projects>
		<buildData progressBarRate="2.187246175207726">
			<progressTimes>
				<Begin>0.000000000000000</Begin>
				<ProductsAdded>0.455548624999965</ProductsAdded>
				<DPConfigured>0.696167562499969</DPConfigured>
				<DPMergeModulesAdded>4.165543249999987</DPMergeModulesAdded>
				<DPClosed>5.643668249999985</DPClosed>
				<DistributionsCopied>6.743742812499992</DistributionsCopied>
				<End>45.719590749999981</End></progressTimes></buildData>
	</msi>
</distribution>
