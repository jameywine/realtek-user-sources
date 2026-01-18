<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">

</style>

<script type="text/javascript" src="js/base64_code.js"></script>

<script type="text/javascript">
<% initProductInfo(); %>
var doubleclick = 0;
var lkmodes = new Array("Bridge", "Route");

var dlmodes = new Array("<% multilang(LANG_AUTO_DIAG);%>", "<% multilang(LANG_DIAG_ON_DEMAND);%>", "<% multilang(LANG_DIAG_ON_MANUAL);%>");
var md802ps = new Array("(<% multilang(LANG_NONE);%>)", "0", "1", "2", "3", "4", "5", "6", "7");
<% initPageEth2(); %>
<% initVlanRange(); %>
var opts = new Array(new Array("lkmode", lkmodes), 
	new Array("applicationtype", apmodes),
	new Array("pppCtype", dlmodes), new Array("vprio", md802ps));

var curlink = null;
var g_dnsMode;
var g_dnsv6Mode;
var cgi = new Object();
var links = new Array();
var lan_interface_num = Ont.InterfaceNum;
var total_lan_port_num = Ont.LanNum;
var wlan_mbssid_num = Ont.SsidNum;
var wlan_start_index = Ont.LanNum;

var ssid2_enable = "<% checkWrite("ssid2_enable"); %>";
var have69 = "<% checkWrite("have_service_tr069"); %>";
var g_jumboMTU = <% checkWrite("support_jumbo_frame_mtu"); %>;
with(links){<% initPageEth(); %>}

	var vArrayStr ="";
	var vEntryIndex = "";
	for(var k in links)
	{
		var lk = links[k];
		if (k == 0) {
			vArrayStr = lk.name;
			vEntryIndex = k;
		}
		else {	
			vArrayStr = vArrayStr + "," + lk.name;
			//vEntryIndex = vEntryIndex + "," + k;
			vEntryIndex = vEntryIndex.concat(k);			
		}		
	}
	vArrayStr = vArrayStr + ",";
	vEntryIndex = vEntryIndex + ",";
		
	var nEntryNum = k; 
	var vEntryName = vArrayStr.split(','); 
//done	
	
    var ssidShowNum = 1;
	ssidShowNum = 2;
   	var vCurrentDHCPv6 = "N/A";
	//var vBindStatus = //"No,No,No,No,No,No,No,No,No,No,No,No,No,No,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1";
	var vBindStatus = "";
	var i=0;
	for(i=0; i<lan_interface_num; i++)
	{
		vBindStatus = vBindStatus + "No,";
	}
	for(i=0; i<(lan_interface_num*2); i++)
	{
		vBindStatus = vBindStatus + "0,";
	}
	for(i=0; i<(lan_interface_num*2); i++)
	{
		if(i != ((lan_interface_num*2) -1)){
			vBindStatus = vBindStatus + "-1,";
		}
		else{
			vBindStatus = vBindStatus + "-1";
		}
	}
	var ppp_flag = 2;
	var manual_flag = 2;
	var vcurConnect = "N/A";
	if(vcurConnect == "Connect_Keep_Alive")
		ppp_flag = 0;
	else if(vcurConnect == "Connect_Manually")
		ppp_flag = 1;	
	vcurConnect = "N/A";
	if(vcurConnect == "connect")
		manual_flag = 0;
	else if((vcurConnect == "disconnect"))
		manual_flag = 1;
	

	var CycleV = "1,2,3,";
	var IFIdxArray = CycleV.split(',');
	var CycleV = "No,";
	var PPPBiArray = CycleV.split(',');

	var IFIdxStore = "1"

	var pppUsrAccess = '|Subscriber,';
	var pppUsrAccessArr = pppUsrAccess.split(",");
	var pppPwdAccess = '|Subscriber,';
	var pppPwdAccessArr = pppPwdAccess.split(",");
	var WanPPP = new Array(null);
	var WanIP = new Array(null);

	var ipv6enable = new Array(new ipv6mode("InternetGatewayDevice.DeviceInfo.X_CT-COM_IPProtocolVersion","3"),null);
	var ipv6version = ipv6enable[0].mode;
	var Wan = Array();
	for (i = 0; i < WanIP.length-1; i++)
	{
		Wan[i] = WanIP[i];
	}
	for (j = 0; j < WanPPP.length-1; j++,i++)
	{
		Wan[i] = WanPPP[j];
	}

	var i = 0;
	var AddFlag = false;
	var SelWanIndex = 0;
	var tr069Configurable = <% getInfo("cwmp_conf"); %>;

	var msg = new Array(6);
	msg[0] = "<% multilang(LANG_OPERATE_SUCCEED);%>！";
	msg[1] = "<% multilang(LANG_MODIFY_FAIL_MAX_8_INTERFACE);%>！";
	msg[2] = "<% multilang(LANG_CREATE_FAIL_ALREADY_8_INTERFACE);%>！";
	msg[3] = "<% multilang(LANG_CREATE_FAIL_ALREADY_8_INTERFACE);%>！";
	msg[4] = "<% multilang(LANG_CREATE_FAIL_ALREADY_8_INTERFACE);%>！";
	msg[5] = "<% multilang(LANG_DELETE_FAIL_WAN_NOT_EXIST);%>！";

	var oldIpVer;
	var UsernameOpenFlag = "1";
	var PasswordOpenFlag = "1";
	var VLANIDOpenFlag = "1";
	if(UsernameOpenFlag == "0")
		lockObj('pppUserName', true);
	if(PasswordOpenFlag == "0")
		lockObj('pppPassword', true);
	if(VLANIDOpenFlag == "0")
		lockObj('vlan', true);

	function RefreshPage()
	{
			location.href = document.location.href;
	}
	
	function isNameUnsafeEx(compareChar)
	{
	   if ( compareChar.charCodeAt(0) > 32
			&& compareChar.charCodeAt(0) < 127)
		  return false; // found no unsafe chars, return false
	   else
		  return true;
	}
	// Check if a name valid
	function isValidNameEx(name) {
	   var i = 0;
	   
	   if(name.length == 0){
	   		return false;
	   }	
	   
	   for ( i = 0; i < name.length; i++ ) {
		  if ( isNameUnsafeEx(name.charAt(i)) == true )
			 return false;
	   }

	   return true;
	}
	
	function setTextContent (sId, sValue)
	{
		var item;
		if (null == (item = getElById(sId)))
		{
				alert(sId + " is not existed" );
				return false;
		}

		item.value = sValue;
		return true;
	}

	function setRadioContent(sId, sValue)
	{
		var item;
		if (null == (item = getElById(sId)))
		{
			alert(sId + " is not existed" );
			return false;
		}

		for (i=0; i<item.length; i++)
		{
			if (item[i].value == sValue)
			{
				item[i].checked = true;
				return true;
			}
		}
		alert("the option which value is " + sValue + " is not existed in " + sId);
		return false;
	}

	function setSelectContent(sId, sValue)
	{
			var item;
			if (null == (item = getElById(sId)))
			{
					alert(sId + " is not existed" );
					return false;
			}

			for (var i = 0; i < item.options.length; i++)
			{
			if (item.options[i].value == sValue)
					{

					item.selectedIndex = i;
					return true;
			}
		}
		alert("the option which value is " + sValue + " is not existed in " + sId);
		return false;
	}


	function setSelectContentByID(sId, id)
	{
		var item;
		if (null == (item = getElById(sId)))
		{
				alert(sId + " is not existed" );
				return false;
		}
		
		item.selectedIndex = id;
		return true;
	}	

	function setCheckContent(sId, value)
	{
		var item;
		if (null == (item = getElById(sId)))
		{
			//alert(sId + " is not existed" );
			return false;
		}

		if ( value == '1' )

		{
			item.checked = true;
		}
		else
		{
			item.checked = false;
		}

		return true;
	}



	function setDisable(sId, flag)
	{
			var item;
			if (null == (item = getElById(sId)))
			{
					alert(sId + " is not existed" );
					return false;
			}

		if ( flag == 1 || flag == '1' )
			{
			 item.disabled = true;
		}
			else
			{
			 item.disabled = false;
		}

		return true;
	}


	function getElementById(sId)
	{
		if (document.getElementById)
		{
			return document.getElementById(sId);
		}
		else if (document.all)
		{
			// old IE
			return document.all(sId);
		}
		else if (document.layers)
		{
			// Netscape 4
			return document.layers[sId];
		}
		else
		{
			return null;
		}
	}


	function getElementByName(sId)
	{    // standard
		if (document.getElementsByName)
		{
			var element = document.getElementsByName(sId);

			if (element.length == 0)
			{
				return null;
			}
			else if (element.length == 1)
			{
				return  element[0];
			}
			return element;
		}
	}


	function getElement(sId)
	{
		 var ele = getElementByName(sId);
		 if (ele == null)
		 {
				return getElementById(sId);
		 }
		 return ele;
	}


	function getElById(sId)
	{
		return getElement(sId);
	}

	function setDisplay (sId, sh)
	{
		var status;
		if (sh > 0)
		{
			status = "";
		}
		else
		{
			status = "none";
		}

		getElement(sId).style.display = status;
	}

	function getRadioVal(sId)
	{
		var item;
		if (null == (item = getElById(sId)))
		{
			alert(sId + " is not existed" );
			return -1;
		}
		for (i = 0; i < item.length; i++)
		{
			if (item[i].checked == true)
			{
			   return item[i].value;
			}
		}

		return -1;
	}

	function getSelectVal(sId)
	{
	   return getValue(sId);
	}

	function getValue(sId)
	{
		var item;
		if (null == (item = getElById(sId)))
		{
			alert(sId + " is not existed" );
			return -1;
		}

		return item.value;
	}

	function getCheckVal(sId)
	{
		var item;
		if (null == (item = getElById(sId)))
		{
			alert(sId + " is not existed" );
			return -1;
		}
		if (item.checked == true)
		{
			return 1;
		}

		else
		{
			return 0;
		}
	}
	
	function check_vlan_reserved(vlanID)
	{
			var num = reservedVlanA.length;
			for(var i = 0; i<num; i++){
					if(vlanID == reservedVlanA[i])
							return true;
			}

			return false;
	}
	
	function DisplayLocation(Selected_Menu)
	{
		var Menu = Selected_Menu.split("->");
		var mMenu = Menu[0];
		var sMenu = Menu[1];
		var mMenuClass;
		var sMenuClass;
	}
		
		
		
	function isPPPproxybiOn()
	{

		if ( 'none' != getElement('ppp_bi').style.display )
		{
			if ( getCheckVal('cb_enable_pppbi') == '1' )
				return 1;
		}

		return 0;
	}
	function checkDupPPPBi()
	{
		var curIdx = "0";
		var i = 0;
		
		if ( 1 == isPPPproxybiOn() )
		{
			for( i = 0; i < nEntryNum; i++ )
			{
				if ( curIdx == vEntryIndex[i] )
					continue;
				if ( 
					'Yes' == PPPBiArray[i]
					)
					return 1;
			}
		}

		return 0;
	}
	
	function getMaxIFIdx()
	{
		var IFIdxLen = IFIdxArray.length;
		var IFIdxStoreV = 0;
		var i = 0;
		var IFIdxV = 0;
		
		if ( isPlusInteger(IFIdxStore) )
			IFIdxStoreV = parseInt(IFIdxStore);
		
		IFIdxStoreV ++;
		
		for ( i = IFIdxStoreV; i <= 99; i ++ )
		{
			if (!isIdExist(i))
				return i;
		}
		
		for ( i = 1; i < IFIdxStoreV; i ++ )
		{
			if (!isIdExist(i))
				return i;
		}

		return 1; 
	}
	
	function isIdExist(ifIdx)
	{
		var i = 0;
		var IFIdxV = 0;
		var IFIdxLen = IFIdxArray.length;
		
		for ( i = 0; i < IFIdxLen; i ++ )
		{
			IFIdxV = parseInt(IFIdxArray[i]);

			if ( IFIdxV == ifIdx )
				return true;
		}
		
		return false;
	}
	

	function trimString(destStr, cTrim)
	{
		var i;
		var j;
		var retStr = '';
		for (i = 0; i < destStr.length; i++)
		{
			if (destStr.charAt(i) != cTrim)
			{
				retStr += destStr.charAt(i);
			}
		}
		return retStr;
	}


	function ipv6mode(domain, mode)
	{
		this.domain = domain;
		this.mode = mode;
	}

	function LoadFrame()
	{
		$("#enableDisplay *").prop("disabled", false);
		with (getElById('ConfigForm'))
		{
			Wan_Flag.value = "0";
			var wanStatus = "N/A";
			if((0 != parseInt(wanStatus)) && (wanStatus != "N/A"))
			{
				if(99 == parseInt(wanStatus))
				{
					alert(msg[5]);
				}
				else{
					alert(msg[parseInt(wanStatus)]);
				}
				document.ConfigForm.submit();
			}
//alert("CurWan is " + CurWan.length-1);

			oldIpVer = getRadioVal("IpVersion");
			if ((CurWan.length-1) > 0)
			{
				WanModeChange();
				if (serviceList.value == "TR069" || serviceList.value == "VOIP" || serviceList.value == "TR069_VOIP" )
				{
					dhcpv6pdflag.value = "No";
					setDisplay('secBind',0);
					setDisplay('secNat',0);
					clearBindList();
					clearbindwireless();
					
					clearbindwireless5G();
					
				}
				else
				{
					var ipVer = getRadioVal("IpVersion");


					setDisplay('secBind',1);


					if((wanMode.value == "Bridge") || ("IPv6" == ipVer)) setDisplay('secNat',0);
					else setDisplay('secNat',1);
				}
				if(linkMode.value == "linkPPP")
					DialMethodChange();
				VLANModeChg();
				
				WanCurrIFIdx.value = getIFIdxvidDomain(getSelectVal('wanId'));
			}
			else
			{
				onChangeSvrList();
				ServiceListLoad(0);
			}
			var isCYE8SFUSupported="N/A";
			var wanuilimit="N/A";
		}
		
		
		//SelWanIndex = 0;
		if(links.length != 0)
		{
			loadPageByWanID(SelWanIndex);
			isTr069Configurable();
		}
			
		RecalcHelpHeight();
	}

	function on_init()
	{
		setSelectContentByID('wanId', SelWanIndex);

		for(var i = 1; i < Ont.SsidNum; i++)
		{
			if(i > 3)
				break;
			setDisplay("secWireless"+i, 1);
		}
		
		LoadFrame();
	}
	
	function loadPageByWanID(selWAN)
	{
		var wanConfig = links[selWAN];
		
		//连接名称：
		setTextContent('wanName', wanConfig.name);
		
		//模式：
		if (wanConfig.cmode == 0) {
			setSelectContent('wanMode',"Bridge");
		}
		else 
		{
			setSelectContent('wanMode',"Route");
		}
		WanModeChange();
		
		//启用
		setCheckContent('cb_enblService', wanConfig.enable);	
		
		//承载业务：	
		if (wanConfig.cmode == 0) //Bridge , application list is only INTERNET/OTHER
		{
			if (wanConfig.applicationtype == 1) 
				setSelectContent('serviceList', 'INTERNET');
			else if (wanConfig.applicationtype == 3)
				setSelectContent('serviceList', 'OTHER');
		}
		else
		{
			if ( wanConfig.applicationtype == 0) {
				if(have69==1)
				{
					ServiceListLoad(2);
					setSelectContent('serviceList', 'TR069_INTERNET');
				}
				else
					setSelectContentByID('serviceList', 2);	
			}
			else if ( wanConfig.applicationtype == 1) {
				if(have69==1)
					setSelectContentByID('serviceList', 0);
				else
					setSelectContentByID('serviceList', 1);	
			}
			else if ( wanConfig.applicationtype == 2){
				if(have69==1)
				{
					ServiceListLoad(2);
					setSelectContent('serviceList', 'TR069');	
				}
				else
					setSelectContentByID('serviceList', 0);	
			}
			else if ( wanConfig.applicationtype == 3){
				if(have69==1)
					setSelectContentByID('serviceList', 3)
				else
					setSelectContentByID('serviceList', 7);	
			}
			else if ( wanConfig.applicationtype == 4) {
				if(have69==1)
					setSelectContentByID('serviceList', 1);	
				else
					setSelectContentByID('serviceList', 3);	
			}
			else if ( wanConfig.applicationtype == 5) {
				if(have69==1)
				{
					ServiceListLoad(2);
					setSelectContent('serviceList', 'TR069_VOIP');	
				}
				else
					setSelectContentByID('serviceList', 4);	
			}
			else if ( wanConfig.applicationtype == 6) {
				if(have69==1)
					setSelectContentByID('serviceList', 2);
				else
					setSelectContentByID('serviceList', 5);	
			}		
			else if ( wanConfig.applicationtype == 7) {
				if(have69==1)
				{
					ServiceListLoad(2);
					setSelectContent('serviceList', 'TR069_VOIP_INTERNET');
				}
				else
					setSelectContentByID('serviceList', 6);
			}	
		}
		onChangeSvrList();
		
		//桥类型： ?? IP_BRIDGE/PPPoE_Bridge
		if (wanConfig.cmode == 0) 
		{
			if(wanConfig.brmode)
				setSelectContent('bridgeMode', "PPPoE_Bridged");
			else
				setSelectContent('bridgeMode', "IP_Bridged");
		}
		
		//DHCP Server启用：
		if(wanConfig.disableLanDhcp)
			setCheckContent('cb_enabledhcp', 0);
		else
			setCheckContent('cb_enabledhcp', 1);

		//绑定选项：
		//itfGroup  //bit0- LAN 1; bit1- LAN 2; ?-; bit 4- WLAN ROOT; bit5- WLAN SSID1; ...
		//1,2,4,8,16,32,64
		if (wanConfig.wlanMode == 2) { //Dual Band
			setDisplay('wlan_table_1', 1);
			setDisplay('wlan_table_2', 1);
		}
		else
		{
			setDisplay('wlan_table_1', 1);
			setDisplay('wlan_table_2', 0);
		}		
		setCheckContent('cb_bindlan1', 0);
		setCheckContent('cb_bindlan2', 0);
		setCheckContent('cb_bindlan3', 0);
		setCheckContent('cb_bindlan4', 0);
#ifdef CONFIG_USER_SUPPORT_EXTERNAL_SWITCH
		setCheckContent('cb_bindlan5', 0);
		setCheckContent('cb_bindlan6', 0);
		setCheckContent('cb_bindlan7', 0);
		setCheckContent('cb_bindlan8', 0);
#endif
		setCheckContent('cb_bindwireless1', 0);
		setCheckContent('cb_bindwireless2', 0);
		setCheckContent('cb_bindwireless3', 0);
		setCheckContent('cb_bindwirelessac1', 0);
		setCheckContent('cb_bindwirelessac2', 0);
		setCheckContent('cb_bindwirelessac3', 0);
		if (wanConfig.itfGroup != 0) {
			var i=0;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindlan1', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindlan2', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindlan3', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindlan4', 1);
			}
			i++;
#ifdef CONFIG_USER_SUPPORT_EXTERNAL_SWITCH
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindlan5', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindlan6', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindlan7', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindlan8', 1);
			}
			i++;
#endif
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindwireless1', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindwireless2', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindwireless3', 1);
			}
			i=i+3;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindwirelessac1', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindwirelessac2', 1);
			}
			i++;
			if (wanConfig.itfGroup & (0x1 << i)){
				setCheckContent('cb_bindwirelessac3', 1);
			}
			i++;
		}		
		
		//链接方式	 
		if ( wanConfig.cmode == 2 ){  //cmode:0- bridge; (1-2)- Route; 2- PPPoE
			setSelectContent('linkMode',"linkPPP");
			//linkMode.value = "linkPPP";
			linkModeSelect();
		} 
		else if ( wanConfig.cmode == 1 ){
			setSelectContent('linkMode',"linkIP");
			//linkMode.value = "linkIP";
			linkModeSelect();
			if (wanConfig.ipDhcp == 0) //static
			{
				setSelectContent("IpMode", "Static");
			}
			else if (wanConfig.ipDhcp == 1) //dhcp
			{
				setSelectContent("IpMode", "DHCP");
			}
		} 
		else //bridge
		{
		}
		
		//IP协议版本：
		if ( wanConfig.IpProtocolType == 1) //IPV4
		{
			setSelectContent('IpVersion', "IPv4" );
		}
		else if ( wanConfig.IpProtocolType == 2 ) //IPV6
		{
			setSelectContent('IpVersion','IPv6' );
		}
		else 
		{
			setSelectContent('IpVersion','IPv4/IPv6' );
		}
		IpVersionChange();
		MTUDispChange();
		
		//VLAN模式：
		if( wanConfig.vlan == 0) //untag
			setSelectContent('VLANMode', 'UNTAG');
		else if (wanConfig.vlan == 1 ) //TAG
		{
			setSelectContent('VLANMode', 'TAG');
			//VLAN ID[1-4094]：
			setTextContent('vlan', wanConfig.vid);			
		}
		else //transparent
			setSelectContent('VLANMode', 'TRANSPARENT');
		VLANModeChg();		
				
		//802.1p[0-7]：
		if (wanConfig.vprio == 0)
			setCheckContent('cb_8021P', 0);
		else {
			setCheckContent('cb_8021P', 1);
			}
		Enable8021PClick();
		
		if (wanConfig.vprio != 0)
			setTextContent('v8021P', wanConfig.vprio-1);
		//组播VLAN ID[1-4094]：
		setTextContent('MulticastVID', wanConfig.mcastVid);
		
		//MTU[128-1492]：
		setTextContent('MTU', wanConfig.mtu);
		//使能NAT：
		setCheckContent('cb_nat', wanConfig.napt);

		//PPPoE拨号模式：
		if( wanConfig.pppCtype == 0) //auto
		{
			setSelectContent('DialMethod', 'Auto');
		}
		else if (wanConfig.pppCtype == 1 ) //on demand
		{
			setTextContent('pppTimeOut', wanConfig.pppIdleTime);
			setSelectContent('DialMethod', 'OnDemand');
		}
		else //manual 
		{
			setSelectContent('DialMethod', 'Manual');
		}
		DialMethodChange();
		
		//IP 地址：	
		setTextContent('wanIpAddress', wanConfig.ipAddr);
		
		//子网掩码：
		setTextContent('wanSubnetMask', wanConfig.netMask);
		
		//缺省网关：
		setTextContent('defaultGateway', wanConfig.remoteIpAddr);
		
		//首选DNS服务器：
		setTextContent('dnsPrimary', wanConfig.v4dns1);
		
		//备用DNS服务器：
		setTextContent('dnsSecondary', wanConfig.v4dns2);
		
		//IPv6地址:
		setTextContent('IdIpv6Addr', wanConfig.Ipv6Addr);
		setTextContent('IdIpv6PrefixLen', wanConfig.Ipv6PrefixLen);
		//IPv6默认网关:(IPv6默认网关不填内容，则自动获取 to-Do) 
		setTextContent('IdIpv6Gateway', wanConfig.Ipv6Gateway);
		
		//IPv6首选DNS服务器:
		setTextContent('IdIpv6Dns1', wanConfig.Ipv6Dns1);
		
		//IPv6备用DNS服务器:
		setTextContent('IdIpv6Dns2', wanConfig.Ipv6Dns2);
		
		//用户名：
		//alert( "PPPoE user=" + decode64(wanConfig.encodePppUserName));
		setTextContent('pppUserName', decode64(wanConfig.encodePppUserName));
		
		//密码：		
		setTextContent('pppPassword', wanConfig.pppPassword);

		if(wanConfig.pppLcpEcho == 0)
			setTextContent('pppoe_alivetime', 60);
		else
			setTextContent('pppoe_alivetime', wanConfig.pppLcpEcho);
		
		//PPPoE路由桥混合模式启用：
		setCheckContent('cb_enable_pppbi', wanConfig.brmode);
		
		//IPv6 WAN信息获取方式:
		//AddrMode Bitmap, bit0: Slaac, bit1: Static, bit2: DS-Lite , bit3: 6rd, bit4: DHCP Clien
		if (wanConfig.AddrMode == 1)
			setSelectContent('IdIpv6AddrType', "SLAAC");
		else if (wanConfig.AddrMode == 2) //Static
			setSelectContent('IdIpv6AddrType', "Static");
		else if (wanConfig.AddrMode == 16) //DHCP
			setSelectContent('IdIpv6AddrType', "DHCP");

		if (wanConfig.IpProtocolType == 2 || wanConfig.IpProtocolType == 3)
			OnIPv6Changed();
		
		//PD使能：
		setCheckContent('cb_enabledpd',wanConfig.iapd);
		cb_pdEnableChange();
		
		//前缀模式： AUTO/Manul  to-Do , auto only right now
		setRadioContent('pdmode', 'Yes');
		pdmodeChange();
		
		//前缀地址： (Manual)
		//首选寿命： (Manual)
		//有效寿命： (Manual)
		
		
		//DS-Lite启用：
		setCheckContent('cb_enabledslite', wanConfig.dslite_enable);
		cb_enabledsliteChange();
		
		//DS-Lite模式：
		setSelectContent('dslitemode', wanConfig.dslite_aftr_mode);
		dslitemodeChange();
		setTextContent('dsliteaddress', wanConfig.dslite_aftr_hostname);
				
		//使能DHCP透传： 

		
	}

	function WriteIpModeList()
	{
		var i = 0;
		var status;
		var isSel = 0;

		if (getSelectVal('linkMode') == 'linkPPP')
			var ipModeArray = new Array('DHCP', 'Static', 'PPPoE');
		else
			var ipModeArray = new Array('DHCP', 'Static');

		//clear first
		var ctrl = getElById('IpMode');
		for(var i=0; i<ctrl.options.length;)
		{
			ctrl.removeChild(ctrl.options[i]);
		}
			
		with ( getElById('IpMode') )
		{
			options.length=0;

			for( i=0; i< ipModeArray.length; i++)
			{
				var opt = new Option(ipModeArray[i], ipModeArray[i]);
				if ( status == opt.value )
				{
					opt.selected = true;
					isSel = i;
				}
				options.add ( opt );
			}
			options[isSel].setAttribute('selected', 'true');
		}
	}

	/*function IpModeSwitch(isIPv6)
	{
		var i = 0;
		var status;
		var isSel = 0;

		var wanConfig = links[SelWanIndex];
		//链接方式	 
		if ( wanConfig.cmode == 2 ){  //cmode:0- bridge; (1-2)- Route; 2- PPPoE
			status = "PPPoE"
		} 
		else if ( wanConfig.cmode == 1 ){			
			if (wanConfig.ipDhcp == 0) //static
			{
				status = "Static";
			}
			else if (wanConfig.ipDhcp == 1) //dhcp
			{
				status = "DHCP";
			}
		}
		
		if(isIPv6==1)
			var ipModeArray = new Array('PPPoE');
		else
			var ipModeArray = new Array('DHCP', 'PPPoE', 'Static');
			
		with ( getElById('IpMode') )
		{
			options.length=0;

			for( i=0; i< ipModeArray.length; i++)
			{
				var opt = new Option(ipModeArray[i], ipModeArray[i]);
				if ( status == opt.value )
				{
					opt.selected = true;
					isSel = i;
				}
				options.add ( opt );
			}
			options[isSel].setAttribute('selected', 'true');
		}

		//IpModeChange();
	}*/

	function IpVersionChange()
	{
		with (getElById('ConfigForm'))
		{
			var ipVer = getSelectVal("IpVersion");
			var ConnType = getSelectVal('wanMode');
			var Serverlist = getSelectVal('serviceList');
			if (ConnType != 'Route')
			{
				setDisplay('divIpVersion', 1);
				setDisplay('secIPv6Div', 0);
				return;
			}
			setDisplay('divIpVersion', 1);
			setDisplay('secIPv6Div', 1);
			if ("IPv4" == ipVer)
			{		
				if (Serverlist == "TR069"  || Serverlist == "VOIP" || Serverlist == "TR069_VOIP" )
				{
					setDisplay('secNat', 0);
					nat.value = "Disabled";
				}
				else
				{
					setDisplay('secNat', 1);
					if ( oldIpVer != ipVer )
					{
						nat.value = "Enable";
						setCheckContent('cb_nat', 1);
					}
				}
				if ('linkIP' == getSelectVal('linkMode'))
				{
					setDisplay('secLinkIP', 1);
					setDisplay('secPppoeItems', 0);
					if (SelWanIndex != -1)
					{
/* iulian marked 					
						if ((Wan[SelWanIndex].addrType == 'DHCP') || (Wan[SelWanIndex].wanConn == "PPPCon"))
						{
							IpMode[0].checked = true;
						}
						else
						{
							IpMode[1].checked = true;
						}
*/						
					}
				}
				else
				{
					setDisplay('secLinkIP', 0);
					setDisplay('secPppoeItems', 1);
				}
				//setDisplay('secPppoe', 0);
	
				if(("Static" == getSelectVal('IpMode'))&& ("linkIP" == getSelectVal('linkMode')))
				{
					setDisplay('secStaticItems', 1);
				}
				else
				{
					setDisplay('secStaticItems', 0);
				}
				setDisplay('TrIpv6AddrType', 0);
				setDisplay('TrIpv6Addr', 0);
				setDisplay('TrIpv6Dns1', 0);
				setDisplay('TrIpv6Dns2', 0);
				setDisplay('TrIpv6Gateway', 0);
				setDisplay('TrIpv6GatewayInfo', 0);
				setDisplay('secIPv6Div', 0);	
			}
			else if ("IPv6" == ipVer)
			{	
				setDisplay('div_dslite', 1);
				setDisplay('secNat', 0);
				nat.value = "Disabled";
				setDisplay('secLinkIP', 0);
				//setDisplay('secPppoe', 0);
				setDisplay('secStaticItems', 0);
				setDisplay('TrIpv6AddrType', 1);
				setDisplay('dslite_1', 1);
				setDisplay('dslite_2', 1);
				setDisplay('PDEnableSec', 1);
				
				var linkstr = getSelectVal('linkMode');
				if(linkstr == "linkIP")
					WriteIPv6List(1);
				else
					WriteIPv6List(0);
			}
			else
			{
				if (Serverlist == "TR069"  || Serverlist == "VOIP" || Serverlist == "TR069_VOIP")
				{
					setDisplay('secNat', 0);
					nat.value = "Disabled";
				}
				else
				{
					setDisplay('secNat', 1);
					if ( oldIpVer != ipVer )
					{
						nat.value = "Enable";
						setCheckContent('cb_nat', 1);
					}
				}
				if ('linkIP' == getSelectVal('linkMode'))
				{
					setDisplay('secLinkIP', 1);
					setDisplay('secPppoeItems', 0);
					if (SelWanIndex != -1)
					{
/*  iulian				
						if ((Wan[SelWanIndex].addrType == 'DHCP') || (Wan[SelWanIndex].wanConn == "PPPCon"))
						{
							IpMode[0].checked = true;
						}
						else
						{
							IpMode[1].checked = true;
						}
*/						
					}
				}
				else
				{
					setDisplay('secLinkIP', 0);
					setDisplay('secPppoeItems', 1);
				}
					//setDisplay('secPppoe', 0);
					if (('linkIP' == getSelectVal('linkMode')) && ("Static" == getSelectVal('IpMode')))
					{
						setDisplay('secStaticItems', 1);
					}
					else
					{
						setDisplay('secStaticItems', 0);
					}
					setDisplay('TrIpv6AddrType', 1);
					if('linkIP' == getSelectVal('linkMode'))
					{
						if(getSelectVal('IpMode') == "DHCP")
						{
							WriteIPv6List(0);
						}
						else if(getSelectVal('IpMode') == "Static")
							WriteIPv6List(2);
						else
							WriteIPv6List(0);
					}
					else
						WriteIPv6List(0);
					
					setDisplay('div_dslite', 0);
				}
				oldIpVer = ipVer;
				
				dsliteShow();
				pdEnableShow();
				ppp_dialMethodChg();

				RecalcHelpHeight();
		}
	}
	
	var changeflag = 1;
	function onChangeSvrList()
	{
		with (getElById('ConfigForm'))
		{
			if ((serviceList.value == 0) && ("PPPoE" == getSelectVal('IpMode')) && (wanMode.value != "Bridge"))
			{
				changeflag = 0;
				secManualDial.style.display = "none";
				pppoe_demand.style.display = "none";
			}
			else if((serviceList.value != 0) && ("PPPoE" == getSelectVal('IpMode')) && (wanMode.value != "Bridge"))
			{
				if(changeflag == 0)
				{
					addOption(DialMethod,1,"<% multilang(LANG_AUTO_CONNECT_WHEN_TRAFFIC);%>");
					addOption(DialMethod,'Manual',"<% multilang(LANG_DIAG_ON_MANUAL);%>");
					changeflag = 1;
				}
			}
			if (serviceList.value == "TR069"   || serviceList.value == "VOIP" || serviceList.value == "TR069_VOIP" )
			{
				dhcpv6pdflag.value = "No";
				cb_nat.checked = false;
				nat.value = "Disabled";
				setDisplay('secBind',0);
				setDisplay('secNat',0);
				clearBindList();
				clearbindwireless();
				
				clearbindwireless5G();
				
			}
			else
			{
				dhcpv6pdflag.value = "Yes";
				cb_nat.checked = true;
				nat.value = "Enable";


				setDisplay('secBind',1);


				if(wanMode.value == "Bridge")
				{
					setDisplay('secNat',0);
					nat.value = "Disabled";
				}
				else
				{
					setDisplay('secNat',1);
				}
			}
			if (AddFlag == true)
			{
				if (serviceList.value == "OTHER" && wanMode.value == "Bridge")
				{
					cb_dhcprelay.checked = true;
				}
				else
				{
					cb_dhcprelay.checked = false;
				}
			}
			IpVersionChange();
			MTUDispChange();
			MultiVIDDispChange();
			dsliteShow();
			pdEnableShow();
			dhcpEnableShow();
			pppoeProxyShow();
			ppp_dialMethodChg();
			isTr069Configurable();
		}
	}
	
	function onSelectSvrList()
	{
		pdDefaultSel = 1;
		enabledhcpSel = 1;
		onChangeSvrList();
		with (getElById('ConfigForm'))
		{
			if (serviceList.value == "OTHER" && wanMode.value == "Bridge")
			{
				cb_dhcprelay.checked = true;
			}
			else
			{
				cb_dhcprelay.checked = false;
			}
		}
	}
	
	function DialMethodChange()
	{
		with (getElById('ConfigForm'))
		{	
			if (DialMethod.value == "Auto" ) //自动模式
			{
				setDisplay('pppoe_demand', 0);
				setDisplay('secManualDial',0);
			}
			else if (DialMethod.value == "Manual") //手动模式 
			{
				setDisplay('pppoe_demand',0);
				setDisplay('secManualDial',1);
			}
			else // on-demand 模式 
			{
				setDisplay('pppoe_demand',1);
				setDisplay('secManualDial',0);
			}
		}
	}
	
	function cb_enblServiceChange()
	{
		if(document.ConfigForm.cb_enblService.checked)
			document.ConfigForm.WanActive.value = "Yes";
		else
			document.ConfigForm.WanActive.value = "No";
	}
	
	function clearBindList()
	{
		var item;
		for (var i = 1; i <= 4; i++)
		{
			item = getElById('secLan' + i);
			if (item != null)
			{
				document.getElementById("secLan" + i).disabled = false;
			}

			item = getElById('cb_bindlan' + i);
			if (item != null)
			{
				document.getElementById("cb_bindlan" + i).checked = false;
			}
		}
	}
	
	function clearbindwireless()
	{
		for (var i = 1; i <= (Ont.SsidNum -1); i++)
		{
			document.getElementById("secWireless" + i).disabled = false;
			document.getElementById("cb_bindwireless" + i).checked = false;
		}
	}
	
	function clearbindwireless5G()
	{
		document.getElementById("secWirelessac1").disabled = false;
		document.getElementById("cb_bindwirelessac1").checked = false;
		document.getElementById("secWirelessac2").disabled = false;
		document.getElementById("cb_bindwirelessac2").checked = false;
		document.getElementById("secWirelessac3").disabled = false;
		document.getElementById("cb_bindwirelessac3").checked = false;
	}
	
	function linkModeSelect()
	{
		with (getElById('ConfigForm'))
		{
			pdDefaultSel = 1;
			isNeedChange = 1;
			var ipVer = getSelectVal("IpVersion");
			var mode = getSelectVal("IpMode");
			if (getSelectVal('linkMode') == 'linkIP')
			{
				if("IPv6" == ipVer)
					WriteIPv6List(1);
				else if("IPv4/IPv6" == ipVer)
				{
					if(mode == "DHCP")
						WriteIPv6List(0);
					else if(mode == "Static")
						WriteIPv6List(2);
					else
						WriteIPv6List(0);
				}

				WriteIpModeList();
				setSelectContent("IpMode", "DHCP");
				setDisplay("secLinkIP", 1);
			}
			else
			{
				if("IPv4" != ipVer)
					WriteIPv6List(0);

				WriteIpModeList();
				setSelectContent("IpMode", "PPPoE");
				setDisplay("secLinkIP", 0);
				DialMethodChange();
			}
			
			IpModeChange();
			IpVersionChange();
			MTUDispChange();
			dsliteShow();
			pdEnableShow();
			dhcpEnableShow();
			pppoeProxyShow();
			ppp_dialMethodChg();
		}
	}

	var isWanModeChg = -1;
	var isAddBtnClick = 0;
	
	function ServiceListLoad(isBridge)
	{
		var bridgeArray = new Array('INTERNET', 'OTHER');
		var i = 0;
		var status = 'TR069_VOIP_INTERNET';
		var isSel = 0;
		
		//var routeArray = new Array("TR069_INTERNET", "INTERNET", "TR069", "Other", "VOIP", "TR069_VOIP", "VOIP_INTERNET", "TR069_VOIP_INTERNET");
		if(have69==1&&isBridge!=2)
			routeArray = new Array('INTERNET', 'VOIP', 'VOIP_INTERNET', 'OTHER');
		else
			routeArray = new Array('TR069', 'INTERNET', 'TR069_INTERNET', 'VOIP', 'TR069_VOIP', 'VOIP_INTERNET', 'TR069_VOIP_INTERNET', 'OTHER');

		with ( getElById('serviceList') )
		{
			options.length=0;

			if ( 1 == isBridge )
			{
				for( i=0; i< bridgeArray.length; i++)
				{
					var opt = new Option(bridgeArray[i], bridgeArray[i]);
					if ( status == opt.value )
					{
						opt.selected = true;
						isSel = i;
					}
					options.add ( opt );
				}
				options[isSel].setAttribute('selected', 'true');
			}
			else
			{
				for( i=0; i< routeArray.length; i++)
				{
					var opt = new Option(routeArray[i], routeArray[i]);
					if ( status == opt.value )
					{
						opt.selected = true;
						isSel = i;
					}
					options.add ( opt );
				}
				options[isSel].setAttribute('selected', 'true');
			}
			
			if ( -1 == isWanModeChg && isBridge!=2 )
				isWanModeChg = isBridge;
			else
			{
				if ( 	isWanModeChg != isBridge && isBridge!=2)
				{
					isWanModeChg = isBridge;
					onSelectSvrList();
				}
			}
		}
	}

	function WanModeChange()
	{
		with (getElById('ConfigForm'))
		{
			if (wanMode.value == "Route")
			{
				ServiceListLoad(0);
				setDisplay('secIpMode',1);
				setDisplay('secRouteItems',1);
				setDisplay('divLink', 1);
				setDisplay('secLinkIP',1);
				//setDisplay('secPppoe',1);
				setDisplay('secbridgeDhcprelay',0);
				//setDisplay('secBridgeType',0);
			
				if (serviceList.value == "TR069" || serviceList.value == "VOIP" || serviceList.value == "TR069_VOIP")
				{
					setDisplay('secNat',0);
				}
				else
				{
					setDisplay('secNat',1);
				}
				//setDisplay('secIgmp',1);
				IpModeChange();

			}
			else if (wanMode.value == "Bridge")
			{
				ServiceListLoad(1);
				setDisplay('secIpMode',0);
				setDisplay('secRouteItems',0);
				setDisplay('divLink', 0);
				setDisplay('secStaticItems',0);
				setDisplay('secPppoeItems',0);
				setDisplay('secLinkIP',0);
				//setDisplay('secPppoe',0);
				//setDisplay('secBridgeType',1);
				//setDisplay('cb_dhcprelay',1); //iulian disable 
				setDisplay('cb_dhcprelay',0);
				//getElement('secbridgeDhcprelay').style.display = "";
				setDisplay('secbridgeDhcprelay',0);
				setRadioContent("IpVersion", "IPv4");
				setDisplay('secNat',0);
				nat.value = "Disabled";
				//setDisplay('secIgmp',0);

			}
			else if (wanMode.value == "multMode")
			{
				setDisplay('secIpMode',1);
				setDisplay('secRouteItems',1);
				setDisplay('secLinkIP',0);
				//setDisplay('secPppoe',1);
				setDisplay('secbridgeDhcprelay',0);
				setSelectContent('IpMode', 'PPPoE');
				setDisplay('secNat',1);
				//setDisplay('secIgmp',1);
				IpModeChange();
			}
			if (AddFlag == true)
			{
				if (serviceList.value == "OTHER" && wanMode.value == "Bridge")
				{
					//cb_dhcprelay.checked = true; //iulian disable
					cb_dhcprelay.checked = false;
				}
				else
				{
					cb_dhcprelay.checked = false;
				}
			}
			IpVersionChange();
			MTUDispChange();
			MultiVIDDispChange();
			dsliteShow();
			pdEnableShow();
			dhcpEnableShow();
			pppoeProxyShow();
			ppp_dialMethodChg();
		}
	}

	function WanModeSelect()
	{
		isNeedChange = 1;
		WanModeChange();
		linkModeSelect();

		with (getElById('ConfigForm'))
		{
		if (serviceList.value == "OTHER" && wanMode.value == "Bridge")
		{
		//cb_dhcprelay.checked = true; //iulian disable
		cb_dhcprelay.checked = false;
		}
		else
		{
		cb_dhcprelay.checked = false;
		}
			if ( serviceList.value != "TR069"
		&& serviceList.value != "VOIP"
		&& serviceList.value != "TR069_VOIP"
		 && 'Route' == wanMode.value )
			{
				nat.value = "Enable";
				setCheckContent('cb_nat', 1);
			}
		}
	}

	function IpModeChange()
	{
		with (getElById('ConfigForm'))
		{
			
			var ipVer = getSelectVal("IpVersion");
			var ipmode = getSelectVal("IpMode");
			if (ipmode == "DHCP") //dhcp
			{
				setDisplay('secStaticItems',0);
				setDisplay('secPppoeItems',0);
				document.ConfigForm.ISPTypeValue.value = "0";
				if("IPv4/IPv6" == ipVer){
					if(getSelectVal('linkMode') == 'linkIP')
						WriteIPv6List(0);
				}
					
			}
			else if (ipmode == "PPPoE") 
			{
				setDisplay('secStaticItems',0);
				setDisplay('secPppoeItems',1);
				document.ConfigForm.ISPTypeValue.value = "2";
			}
			else if (ipmode == "Static")
			{
				setDisplay('secStaticItems',1);
				setDisplay('secPppoeItems',0);
				document.ConfigForm.ISPTypeValue.value = "1";
				if("IPv4/IPv6" == ipVer){
					if(getSelectVal('linkMode') == 'linkIP')
						WriteIPv6List(2);
				}
			}
		}
		RecalcHelpHeight();
	}
	
	function cb_bindflagChange()
	{
		with (getElById('ConfigForm'))
		{
			if (cb_bindflag.checked == true)
			{
				bindflag.value = "Yes";
				setDisplay('secBind',1);
				if(wanMode.value == "Bridge")
					setDisplay('secbridgeDhcprelay',0);
				else
					setDisplay('secbridgeDhcprelay',0);
				
			}
			else
			{
				bindflag.value = "No";
				setDisplay('secBind',0);
				setDisplay('secbridgeDhcprelay',0);
			}
		}
	}

	function Enable8021PClick()
	{
		document.ConfigForm.v8021P.value = 0;
		if(document.ConfigForm.cb_8021P.checked)
		{
			document.ConfigForm.v8021PClick.value = "Yes";
			setDisplay('v8021P', 1);
		}
		else
		{
			document.ConfigForm.v8021PClick.value = "No";
			setDisplay('v8021P', 0);
		}
	}
	
	function EnableNatClick()
	{
		if(document.ConfigForm.cb_nat.checked)
			document.ConfigForm.nat.value = "Enable";
		else
			document.ConfigForm.nat.value = "Disabled";
	}
	
	function EnableIGMPProxyClick()
	{
		if(document.ConfigForm.cb_enblIgmp.checked)
			document.ConfigForm.enblIgmp.value = "Yes";
		else
			document.ConfigForm.enblIgmp.value = "No";
	}
	
	function EnableDHCPRealy()
	{
		if(document.ConfigForm.cb_dhcprelay.checked)
			document.ConfigForm.dhcprelay.value = "Yes";
		else
			document.ConfigForm.dhcprelay.value = "No";
	}
	
	function isDigit(val) {
		if (val < '0' || val > '9')
			return false;
		return true;
	}
	
	function isDecimalDigit(digit)
	{
		if ( digit == "" )
		{
			return false;
		}
		for ( var i = 0 ; i < digit.length ; i++ )
		{
			if ( !isDigit(digit.charAt(i)) )
			{
				return false;
			}
		}
		return true;
	}
	
	function isUseableIpAddress(address)
	{
		var num = 0;
		var addrParts = address.split('.');
		if (addrParts.length != 4)
		{
			return false;
		}
		if (isDecimalDigit(addrParts[0]) == false)
		{
			return false;
		}
		
		num = parseInt(addrParts[0]);
		if (!(num >= 1 && num <= 223 && num != 127))
		{
			return false;
		}
		
		for (var i = 1; i <= 2; i++)
		{
			if (isDecimalDigit(addrParts[i]) == false)
			{
				return false;
			}
			num = parseInt(addrParts[i]);
			if (!(num >= 0 && num <= 255))
			{
				return false;
			}
		}
		
		if (isDecimalDigit(addrParts[3]) == false)
		{
			return false;
		}
		
		num = parseInt(addrParts[3]);
		if (!(num >= 1 && num <= 254))
		{
			return false;
		}
		return true;
	}


	function CheckForm(type)
	{
		if (type == 0)
		{
			return true;
		}
		
		with (getElById('ConfigForm'))
		{
			if (wanId.length == 0)
			{
			alert("<% multilang(LANG_NO_WAN_CREATE_NEWONE);%>！");
			return false;
			}
/*
			if ( serviceList.value.indexOf('TR069') >= 0 )
			{
				for(var i=0; i< (CurWan.length-1); i++)
				{
					if ( false == AddFlag && curSetIndex.value == CurWan[i].domain )
						continue;
						
					if ( CurWan[i].WanName.indexOf('TR069') >= 0 )
					{
						alert('只能创建一个TR069 WAN口。');
						return false;
					}
				}
			}
*/
			if ( 'TAG' == VLANMode.value )
			{
				var v = vlan.value;
				if(isPlusInteger(v) == false)
				{
					alert("VLAN ID<% multilang(LANG_ILLEGAL);%>！");
					return false;
				}
				else
				{
					if ((v == "") || (v < 1) || (v > 4094))
					{
						alert("VLAN ID<% multilang(LANG_ILLEGAL);%>！");
						return false;
					}
					
					if (check_vlan_reserved(v))
					{
						alert("VLAN ID<% multilang(LANG_ILLEGAL);%>！<% multilang(LANG_NO_USE_SYSTEM_RESERVER);%>VLAN ID!");
						return false;					
					}
				}
			}

			if ( 'TAG' == VLANMode.value )
			{
				var v = v8021P.value;
				if (isPlusInteger(v) == false)
				{
					alert("802.1p<% multilang(LANG_ILLEGAL);%>！");
					return false;
				}
				else
				{
					if ((v == "") || (v < 0) || (v > 7))
					{
						alert("802.1p<% multilang(LANG_ILLEGAL);%>！");
						return false;
					}
				}
			}

			if ( 'none' != getElement('mulvidsec').style.display )
			{
				var v = MulticastVID.value;
				if ( 0 != v.length)
				{
					if (isPlusInteger(v) == false)
					{
						alert("<% multilang(LANG_MCAST_VLAN);%> ID<% multilang(LANG_ILLEGAL);%>！");
						return false;
					}
					else
					{
						if ( v < 0 || v > 4094 )
						{
							alert("<% multilang(LANG_MCAST_VLAN);%> ID<% multilang(LANG_ILLEGAL);%>！");
							return false;
						}
						
						if ( (v!=0) && (check_vlan_reserved(v)))
						{
							alert("<% multilang(LANG_MCAST_VLAN);%> ID<% multilang(LANG_ILLEGAL);%>！<% multilang(LANG_NO_USE_SYSTEM_RESERVER);%>VLAN ID!");
							return false;					
						}						
					}
				}
				MulVIDUsed.value = 'Yes';
			}
			else
				MulVIDUsed.value = 'No';

			if ( 'none' != getElement('MTUsec').style.display )
			{
				var v = MTU.value;
				var pppMTU=g_jumboMTU-8;
				var ipDsliteMTU=g_jumboMTU-40;
				var pppDsliteMTU=g_jumboMTU-48;
				var mtudescrip = new Array('MTU[576-'+pppMTU+']', 'MTU[576-'+g_jumboMTU+']', 'MTU[1280-'+pppMTU+']', 'MTU[1280-'+g_jumboMTU+']','MTU[1320-'+pppDsliteMTU+']','MTU[1320-'+ipDsliteMTU+']','MTU[576-'+g_jumboMTU+']');
				
				if (isPlusInteger(v) == false)
				{
					alert("<% multilang(LANG_ERROR_INVALID_MTU);%>");
					return false;
				}
				else
				{
					if (getSelectVal('linkMode') == 'linkPPP')
					{
						if ('IPv4' == getRadioVal('IpVersion'))
						{
							if ((v == '') || ( 0 != v && (v < 576) || (v > pppMTU)))
							{
								alert("<% multilang(LANG_ERROR_INVALID_MTU);%> "+mtudescrip[0]);
								return false;
							}
						}
						else
						{
							if (getCheckVal('cb_enabledslite') == 1){
								if ((v == '') || ( 0 != v && (v < 1320) || (v > pppDsliteMTU)))
								{
									alert("<% multilang(LANG_ERROR_INVALID_MTU);%> "+mtudescrip[4]);
									return false;
								}					
							}else{

								if ((v == '') || ( 0 != v && (v < 1280) || (v > pppMTU)))
								{
									alert("<% multilang(LANG_ERROR_INVALID_MTU);%> "+mtudescrip[2]);
									return false;
								}					
							}
						}
					}
					else
						{
						if ('IPv4' == getRadioVal('IpVersion'))
						{				
							if ((v == '') || ( 0 != v && (v < 576) || (v > g_jumboMTU)))
							{
								alert("<% multilang(LANG_ERROR_INVALID_MTU);%> "+mtudescrip[1]);
								return false;
							}
						}
						else
						{
							if (getCheckVal('cb_enabledslite') == 1){
								if ((v == '') || ( 0 != v && (v < 1320) || (v > ipDsliteMTU)))
								{
									alert("<% multilang(LANG_ERROR_INVALID_MTU);%> "+mtudescrip[5]);
									return false;
								}				
							}
							else
							{
								if ((v == '') || ( 0 != v && (v < 1280) || (v > g_jumboMTU)))
								{
									alert("<% multilang(LANG_ERROR_INVALID_MTU);%> "+mtudescrip[6]);
									return false;
								}
							}
						}
					}				
				}
			}

			if ( 'none' != getElement('PDEnableSec').style.display )
			{
				PDUsed.value = 'Yes';
				if (getCheckVal('cb_enabledpd') == 1)
					enablepd.value = 'Yes';
				else
					enablepd.value = 'No';		
			}
			else
				PDUsed.value = 'No';

			if ( 'none' != getElement('pdmode_1').style.display )
			{
				pdmodeUsed.value = 'Yes';
				if ( getRadioVal('pdmode') == 'No' )
				{
					var prefixObjs = pdprefix.value.split('/');
					if ( prefixObjs.length != 2 )
					{
						alert("<% multilang(LANG_PREFIX_ADDR);%><% multilang(LANG_ILLEGAL);%>！<% multilang(LANG_FORMAT);%>XXXX.XXXX.XXXX.XXXX::/XX");
						return false;	
					}

					if ( true != isGlobalIpv6Address(prefixObjs[0]) )
					{
						alert("<% multilang(LANG_MAPE_BMR_LOCAL_IPV6_PREFIX);%><% multilang(LANG_ILLEGAL);%>！<% multilang(LANG_FORMAT);%>XXXX.XXXX.XXXX.XXXX::");
						return false;
					}

					var TemLen = parseInt(prefixObjs[1]);
					if ( true != isPlusInteger(prefixObjs[1]) || true == isNaN(TemLen) || TemLen > 64 || TemLen < 0)
					{
						alert("<% multilang(LANG_MAPE_IPV6_PREFIX_INVALID_LEN);%>");
						return false;	
					}
					
					switch ( CheckPDTime(pdprefixptime.value, pdprefixvtime.value) )
					{
						case 1 :
							alert('<% multilang(LANG_PREFIX_PERFERR_TIME);%> : "' + pdprefixptime.value + '" <% multilang(LANG_ILLEGAL);%> !');
							return false;
						case 2 :
							alert('<% multilang(LANG_PREFIX_VALID_TIME);%> : "' + pdprefixvtime.value + '" <% multilang(LANG_ILLEGAL);%> !');
							return false;
						case 3 :
							alert('<% multilang(LANG_PREFIX_VALID_TIME);%> : ' + pdprefixvtime.value + '<% multilang(LANG_MUST_LARGE_THAN);%><% multilang(LANG_PREFIX_PERFERR_TIME);%> : ' + pdprefixptime.value);
							return false;
					}
				}
			}
			else
				pdmodeUsed.value = 'No';
				if ( 'none' != getElement('enabledhcpsec').style.display )
				{
					if (getCheckVal('cb_enabledhcp') == 1)
						enable_dhcp.value = '1';
					else
						enable_dhcp.value = '0';
				}
				else
					enable_dhcp.value = '0';

			//if (getElement('secPppoeItems').style.display != "none")
			if ((getSelectVal('wanMode') == 'Route')&&(getSelectVal('linkMode') == 'linkPPP'))
			{
				if (getElement('pppoe_demand').style.display != "none")
				{
					if (isPlusInteger(pppTimeOut.value) == false)
					{
						alert("<% multilang(LANG_TIMEOUT_ILLEGAL);%>！");
						return false;
					}
					else
					{
						if ((getElement('pppTimeOut').value < 1) || (getElement('pppTimeOut').value > 4320)
						|| (getElement('pppTimeOut').value == ''))
						{
							alert("<% multilang(LANG_TIMEOUT_ILLEGAL);%>！");
							return false;
						}
					}

				}		
				if (isValidNameEx(pppUserName.value) == false)
				{
					alert("<% multilang(LANG_LOGIN_ID);%><% multilang(LANG_ILLEGAL);%>");
					return false;
				}
				if (isValidNameEx(pppPassword.value) == false)
				{
					alert("<% multilang(LANG_PASSWORD);%><% multilang(LANG_ILLEGAL);%>");
					return false;
				}

				var katime = pppoe_alivetime.value;
				if (isPlusInteger(katime) == false)
				{
					alert("Keep alive time<% multilang(LANG_ILLEGAL);%>！");
					return false;
				}
				else if((katime == '') || (katime < 5) || (katime > 60))
				{
					alert("Keep alive time<% multilang(LANG_MUST_BETWEEN_5_60_SECS);%>！");
					return false;
				} 
				
				setTextContent('encodePppUserName', encode64(pppUserName.value));
				setTextContent('encodePppPassword', encode64(pppPassword.value));				
			}
			
			if ((getElement('secStaticItems').style.display != "none")
			&& ("IPv6" != getRadioVal("IpVersion")))
			{
				if (WanIP != null)
				{
					var iloop;
					for (iloop = 0; iloop< WanIP.length-1; iloop++)
					{
						if ( wanIpAddress.value == WanIP[iloop].wanIpAddress)
						{
							alert("<% multilang(LANG_IP_ADDRESS);%>" + WanIP[iloop].conName + "<% multilang(LANG_ADDR_CONFLICT);%>!") ;
							return false;
						}
					}
				}

				//if (!isAbcIpAddress(wanIpAddress.value))
				if (!sji_checkvip(wanIpAddress.value))
				{
					alert("<% multilang(LANG_IP_ADDRESS);%><% multilang(LANG_ILLEGAL);%>！");
					wanIpAddress.focus();
					return false;
				}
				
				//if (!isValidSubnetMask(wanSubnetMask.value))
				if (!sji_checkmask(wanSubnetMask.value))
				{
					alert("<% multilang(LANG_SUBNET_MASK);%><% multilang(LANG_ILLEGAL);%>！");
					wanSubnetMask.focus();
					return false;
				}
/*				
				if (!isHostIpWithSubnetMask(wanIpAddress.value, wanSubnetMask.value))
				{
					alert("IP地址和子网掩码不匹配");
					wanIpAddress.focus();
					return false;
				}
	*/			
				//if (!isAbcIpAddress(defaultGateway.value))
				if (!sji_checkvip(defaultGateway.value))
				{
					alert("<% multilang(LANG_GATEWAY);%><% multilang(LANG_ILLEGAL);%>！");
					defaultGateway.focus();
					return false;
				}
				
				//if (!isAbcIpAddress(dnsPrimary.value))
				if (!sji_checkvip(dnsPrimary.value))
				{
					alert("<% multilang(LANG_PRIMARY_DNS);%><% multilang(LANG_ILLEGAL);%>！");
					dnsPrimary.focus();
					return false;
				}
				
				if (!isUseableIpAddress(dnsPrimary.value))
				{
					alert("<% multilang(LANG_PRIMARY_DNS);%><% multilang(LANG_ILLEGAL);%>！");
					dnsPrimary.focus();
					return false;
				}
				
				//if (dnsSecondary.value != '' && !isAbcIpAddress(dnsSecondary.value))
				if (dnsSecondary.value != '' && !sji_checkvip(dnsSecondary.value))
				{
					alert("<% multilang(LANG_SECONDARY_DNS);%><% multilang(LANG_ILLEGAL);%>！");
					dnsSecondary.focus();
					return false;
				}
				
				if (dnsSecondary.value != '' && !isUseableIpAddress(dnsSecondary.value))
				{
					alert("<% multilang(LANG_SECONDARY_DNS);%><% multilang(LANG_ILLEGAL);%>！");
					dnsSecondary.focus();
					return false;
				}
			}
			
			if ((secIPv6Div.style.display != "none"))
			{
				if ('IPv4' != getRadioVal('IpVersion'))
				{
					if (TrIpv6Addr.style.display != "none")
					{
						if (!isGlobalIpv6Address(getValue('IdIpv6Addr')))
						{
							alert("<% multilang(LANG_IPV6_ADDRESS2);%><% multilang(LANG_ILLEGAL);%>!");
							return false;
						}
						
						var v = getValue('IdIpv6PrefixLen');
						if(isPlusInteger(v) == false)
						{
							alert("<% multilang(LANG_IPV6_PREFIX_LENGTH);%><% multilang(LANG_ILLEGAL);%>!");
							return false;
						}
						else
						{
							if ((v == "") || (v <= 0) || (v > 128))
							{
								alert("<% multilang(LANG_IPV6_PREFIX_LENGTH);%><% multilang(LANG_ILLEGAL);%>!");
								return false;
							}
							
							if (v.length > 1 && v.charAt(0) == '0')
							{
								alert("<% multilang(LANG_IPV6_PREFIX_LENGTH);%><% multilang(LANG_ILLEGAL);%>!");
								return false;
							}
						}
						
						if (!isUnicastIpv6Address(getValue('IdIpv6Dns1')))
						{
							alert("IPv6<% multilang(LANG_PRIMARY_DNS);%><% multilang(LANG_ILLEGAL);%>");
							return false;
						}
						
						var v1 = getValue('IdIpv6Dns2');
						if (v1 != '' && !isUnicastIpv6Address(v1))
						{
							alert("IPv6<% multilang(LANG_SECONDARY_DNS);%><% multilang(LANG_ILLEGAL);%>");
							return false;
						}
					}
					
					var v2 = getValue('IdIpv6Gateway');
					if (v2 != '' && !isUnicastIpv6Address(v2))
					{
						alert("<% multilang(LANG_IPV6_GATEWAY);%><% multilang(LANG_ILLEGAL);%>");
						return false;
					}
				}
			}
				
			if ( 'none' != getElement('dslite_1').style.display )
			{
				if (getCheckVal('cb_enabledslite') == 1)
					enabledslite.value = 'Yes';
				else
					enabledslite.value = 'No';

				dsliteUsed.value = 'Yes';
			}
			else
				dsliteUsed.value = 'No';

			if ( 'none' != getElement('ppp_bi').style.display )
			{
				pppbiUsed.value = 'Yes';
				if ( getCheckVal('cb_enable_pppbi') == '1' )
				{
					if ( 1 == checkDupPPPBi() )
					{
							alert("<% multilang(LANG_ONLY_SUPPORT_ONE_BRIDGE_HYBRID);%>");
							return false;
					}
					enablepppbi.value = 'Yes';
				}
				else
					enablepppbi.value = 'No';
			}
			else
				pppbiUsed.value = 'No';
		}



		mode = getSelectVal('wanMode');
		ipMode = getRadioVal('IpMode');
		brMode = getSelectVal('bridgeMode');
		var type = getLinkType(mode,ipMode,brMode);
		var wanType = getWanType(mode,ipMode,brMode);
		var BindArray = new Array();
		var j = 0;
		
		for (var i = 1; i <= ssidShowNum; i++)
		{
			var len = 'InternetGatewayDevice.LANDevice.1.'.length;
			if (getCheckVal('cb_bindlan'+i) == 1)
				BindArray[j++] = getValue('cb_bindlan'+i).substr(len);
			if (getCheckVal('cb_bindwireless'+i) == 1)
				BindArray[j++] = getValue('cb_bindwireless'+i).substr(len);
		}
		if (BindArray.length > 0)
		{
			for (var j = 0; j < Wan.length; j++)
			{
				if ((j != SelWanIndex) && (Wan[j].bind != ""))
				{
					if (mode == "Bridge")
					{
						for (i = 0; i < BindArray.length; i++)
						{
							if (Wan[j].bind.indexOf(BindArray[i]) >= 0)
							{
								alert('<% multilang(LANG_WAN_BINDING_ERROR_MSG);%>！');
								return false;
							}
						}
					}
					else
					{
						if (getRadioVal('IpVersion') == 'IPv4')
						{
							if ((Wan[j].ConnectionType.indexOf("Bridge") >= 0)
							|| (Wan[j].xIpv4Enable == 1))
							{
								for (i = 0; i < BindArray.length; i++)
								{
									if (Wan[j].bind.indexOf(BindArray[i]) >= 0)
									{
										alert('<% multilang(LANG_WAN_BINDING_ERROR_MSG);%>！');
										return false;
									}
								}
							}
						}
						else if (getRadioVal('IpVersion') == 'IPv6')
						{
							if ((Wan[j].ConnectionType.indexOf("Bridge") >= 0)
							|| (Wan[j].xIpv6Enable == 1))
							{
								for (i = 0; i < BindArray.length; i++)
								{
									if (Wan[j].bind.indexOf(BindArray[i]) >= 0)
									{
										alert('<% multilang(LANG_WAN_BINDING_ERROR_MSG);%>！');
										return false;
									}
								}
							}
						}
						else
						{
							for (i = 0; i < BindArray.length; i++)
							{
								if (Wan[j].bind.indexOf(BindArray[i]) >= 0)
								{
									alert('<% multilang(LANG_WAN_BINDING_ERROR_MSG);%>！');
									return false;
								}
							}
						}
					}
				}
			}
		}

		return true;
	}

	function ManualConnectSubmit()
	{
		if (AddFlag == true)
		{
			return;
		}
		//setDisable('btnRemoveCnt',1);
		setDisable('btnOK',1);
		//setDisable('btnAddCnt',1);
		setDisable('pppDialButton',1);
		setDisable('pppLinkDownButton',1);
		document.ConfigForm.Wan_Flag.value = "3";
		document.ConfigForm.submit();
	}

	function ManualDisconnectSubmit()
	{
		if (AddFlag == true)
		{
			return;
		}
		//setDisable('btnRemoveCnt',1);
		setDisable('btnOK',1);
		//setDisable('btnAddCnt',1);
		setDisable('pppDialButton',1);
		setDisable('pppLinkDownButton',1);
		document.ConfigForm.Wan_Flag.value = "4";
		document.ConfigForm.submit();
	}
	
	function resetTextContent()
	{
		var Inputs = document.getElementsByTagName("input");
		for (var i = 0; i < Inputs.length; i++)
		{
			if (Inputs[i].type == "text" || Inputs[i].type == "password" )
			{
				Inputs[i].value = '';
			}
		}
	}
	
	function AddOption(selItem,value,text,ifSelected)
	{
		var option = document.createElement("option");
		option.innerHTML = text;
		option.value = value;
		option.selected = ifSelected;
		selItem.appendChild(option);
	}
	
	function RemoveOption(selItem,index)
	{
		selItem.removeChild(selItem.options[index]);
	}
	
	function CancelAddCnt()
	{
		with (getElById('ConfigForm'))
		{
			RemoveOption(getElement('wanId'),wanId.length - 1);
			AddFlag = false;
			btnAddCnt.disabled = false;
		}
	}
	
	function onCancel()
	{
		var wanIdItem = getElement('wanId');
		if (wanIdItem.value == -1)
		{
			CancelAddCnt();
			if (wanIdItem.length > 0)
			{
				WanIdChange();
			}
		}
		else 
			RefreshPage();
	}
	
	function getBind(bindstr,cb_str)
	{
		if (getCheckVal(cb_str) == 1)
		{
			if (bindstr == '')
			{
				return  getValue(cb_str);
			}
			else
			{
				return  ',' + getValue(cb_str);
			}
		}
		return '';
	}

	
	function getLinkType(mode,ipMode,brMode)
	{
		if (mode == "Route")
		{
			if (ipMode == 'PPPoA')
			{
				return 'PPPoA';
			}
			else if (ipMode == 'IPoA')
			{
				return 'IPoA';
			}
			else if (ipMode == 'CIP')
			{
				return 'CIP';
			}
			else
			{
				return 'EoA';
			}
		}
		else if (mode == "Bridge")
		{
			return 'EoA';
		}
	}
	
	function getWanType(mode,ipMode,brMode)
	{
		var LinkType = getLinkType(mode,ipMode,brMode);
		if (mode == 'Bridge' && LinkType == 'EoA')
		{
			if (brMode == 'IP_Bridged')
			{
				return 'WANIPConnection';
			}
			else
			{
				return 'WANPPPConnection';
			}
		}
		if ((LinkType == 'EoA' && ipMode == 'PPPoE') || (LinkType == 'PPPoA'))
		{
			return 'WANPPPConnection';
		}
		else if ((LinkType == 'EoA' && ipMode != 'PPPoE') || (LinkType == 'IPoA') || (LinkType == 'CIP'))
		{
			return 'WANIPConnection';
		}
	}
	
	function VLANModeChg()
	{
		with (getElById('ConfigForm'))
		{
			switch (VLANMode.value)
			{
				case 'TAG':
					setDisplay('vlansec', 1);
					setDisplay('priosec', 1);
					vlanId.value = "Yes";
					vlanPri.value = "Yes";
				if ( 0 == v8021P.value.length )
					v8021P.value = '0';
				break;

				case 'UNTAG':
				case 'TRANSPARENT':
					setDisplay('vlansec', 0);
					setDisplay('priosec', 0);
					vlanId.value = "No";
					vlanPri.value = "No";
				break;

				default:
				break;
			}
		}
	}

	var isNeedChange = 0;
	function MTUDispChange()
	{
		var pppMTU=g_jumboMTU-8;
		var ipDsliteMTU=g_jumboMTU-40;
		var pppDsliteMTU=g_jumboMTU-48;
		var mtudescrip = new Array('MTU[576-'+pppMTU+']:', 'MTU[576-'+g_jumboMTU+']:', 'MTU[1280-'+pppMTU+']:', 'MTU[1280-'+g_jumboMTU+']:','MTU[1320-'+pppDsliteMTU+']:','MTU[1320-'+ipDsliteMTU+']:','MTU[576-'+g_jumboMTU+']:');
		with (getElById('ConfigForm'))
		{
			if ( 'Route' == wanMode.value )
			{
				setDisplay('MTUsec', 1);
				if (AddFlag == true || isNeedChange)
				{
					isNeedChange = false;
					if (getSelectVal('linkMode') == 'linkPPP')
						MTU.value = 1492;
					else
						MTU.value = 1500;
				}

				if (getSelectVal('linkMode') == 'linkPPP')
				{
					if ('IPv4' == getRadioVal('IpVersion'))
						getElement("MIUDescrip").innerHTML = mtudescrip[0];
					else{

						if (getCheckVal('cb_enabledslite') == 1){
							getElement("MIUDescrip").innerHTML = mtudescrip[4];	
						}else
						{
							getElement("MIUDescrip").innerHTML = mtudescrip[2];
						}
					}
				}
				else
				{
					if ('IPv4' == getRadioVal('IpVersion'))			
						getElement("MIUDescrip").innerHTML = mtudescrip[1];
					else{

						if (getCheckVal('cb_enabledslite') == 1){
							getElement("MIUDescrip").innerHTML = mtudescrip[5];	
						}else{
							getElement("MIUDescrip").innerHTML = mtudescrip[3];		
						}

					}
				}
			}
			else
			{
				setDisplay('MTUsec', 1);
				getElement("MIUDescrip").innerHTML = mtudescrip[6];
			}
		}
	}

	function MultiVIDDispChange()
	{
		var svrList;

		with (getElById('ConfigForm'))
		{
			svrList = serviceList.value;
			if ( svrList.indexOf('INTERNET') >= 0 || svrList.indexOf('OTHER') >= 0 )
				setDisplay('mulvidsec', 1);
			else
				setDisplay('mulvidsec', 0);
		}
	}

	function dsliteShow()
	{
		var ipVer;
		var svrList;
		var mode;
		var addrType;

		ipVer = getSelectVal('IpVersion');
		svrList = getSelectVal('serviceList');
		mode = getSelectVal('wanMode');

		if ( 'Route' == mode && 
			'IPv6' == ipVer && svrList.indexOf('INTERNET') >= 0)
		{
			setDisplay('dslite_1', 1);
			var modeObj = document.getElementsByName('dslitemode');
			if ( modeObj.length >= 2 )
			{
				modeObj[0].disabled = false;
				modeObj[1].disabled = false;
			}
			addrType = getSelectVal('IdIpv6AddrType');
			if ( 'Static' == addrType )
			{
				if ( modeObj.length >= 2 )
				{
					modeObj[0].disabled = true;
					modeObj[1].checked = true;
				}
			}
			cb_enabledsliteChange();
		}
		else
		{
			setDisplay('dslite_1', 0);
			setDisplay('dslite_2', 0);
			setDisplay('dslite_3', 0);
		}

	}

	function cb_enabledsliteChange()
	{
		with (getElById('ConfigForm'))
		{
			if ( 1 == getCheckVal('cb_enabledslite') )
			{
				setDisplay('dslite_2', 1);
				dslitemodeChange();
			}
			else
			{
				setDisplay('dslite_2', 0);
				setDisplay('dslite_3', 0);
			}
		}
		MTUDispChange();
	}

	function dslitemodeChange()
	{

		var mode;

		with (getElById('ConfigForm'))
		{
			mode = getSelectVal("dslitemode");
			switch (mode)
			{
				case '1':
					setDisplay('dslite_3', 1);
					break;
				default:
					setDisplay('dslite_3', 0);
					break;	
			}
		}
	 
	}

	var pdDefaultSel = 0;
	function pdEnableShow()
	{
		var ipVer;
		var mode;
		var svrList;

		ipVer = getSelectVal('IpVersion');
		mode = getSelectVal('wanMode');
		svrList = getSelectVal('serviceList');
		addrType = getSelectVal('IdIpv6AddrType');

		if ( 'Route' == mode && 'IPv4' != ipVer
			&& (svrList.indexOf('INTERNET') >= 0 || svrList.indexOf('OTHER') >= 0) )
		{
			if (addrType == 'Static')
			{
				setDisplay('PDEnableSec', 0);
				setCheckContent('cb_enabledpd', 0);
			}
			else {
				setDisplay('PDEnableSec', 1);
				if ( svrList.indexOf('INTERNET') >= 0 && 1 == pdDefaultSel )
					setCheckContent('cb_enabledpd', 1);
				pdDefaultSel = 0;
				pdModeShow( getCheckVal('cb_enabledpd') );
			}
		}
		else
		{
			setDisplay('PDEnableSec', 0);
			pdModeShow(0);
		}
	}

	function cb_pdEnableChange()
	{
			var pdEnable = getCheckVal('cb_enabledpd');
			pdModeShow(pdEnable);

	}

	function pdModeShow( show )
	{
		addrType = getSelectVal('IdIpv6AddrType');
/*		//disable auto/manual mode for PD
		if ( 1 == show )
		{
			setDisplay('pdmode_1', 1);
			var modeObj = document.getElementsByName('pdmode');
			if ( modeObj.length >= 2 )
			{
				modeObj[0].disabled = false;
				modeObj[1].disabled = false;
			}

			if ( 'Static' == addrType )
			{
				if ( modeObj.length >= 2 )
				{
					modeObj[0].disabled = true;
					modeObj[1].checked = true;
				}
			}

			pdmodeChange();
		}
		else */
		{
			setDisplay('pdmode_1', 0);
			pdStaticCfgShow(0);
		}
	}

	function pdmodeChange()
	{
		var pdmode_sel;

		pdmode_sel = getRadioVal('pdmode');
		if ( 'No' == pdmode_sel )
			pdStaticCfgShow(1);
		else
			pdStaticCfgShow(0);
	}

	function pdStaticCfgShow( show )
	{
		setDisplay('pdmode_2', show);
		setDisplay('pdmode_3', show);
		setDisplay('pdmode_4', show);
	}

	function CheckPDTime(Time1,Time2)
	{
		var TemTime1 = Time1;
		var TemTime2 = Time2;

		if ( TemTime1.length > 10 || '' == TemTime1 )
			return 1;
		if ( TemTime2.length > 10 || '' == TemTime2 )
			return 2;
		if ( true != isPlusInteger(TemTime1))
			return 1;
		if ( true != isPlusInteger(TemTime2))
			return 2;

		TemTime1 = parseInt(Time1);
		TemTime2 = parseInt(Time2);
		if ( TemTime1 > 4294967295 || TemTime1 < 600 )
			return 1;
		if ( TemTime2 > 4294967295 || TemTime2 < 600 )
			return 2;
		if ( TemTime2 <= TemTime1 )
				return 3;

		return true;
	}

	var enabledhcpSel = 0;
	function dhcpEnableShow()
	{

		var svrList;

		svrList = getSelectVal('serviceList');

		if ( 'TR069' == svrList
			|| 'VOIP' == svrList
			|| 'TR069_VOIP' == svrList )
		{
			setDisplay('enabledhcpsec', 0);
			setCheckContent('cb_enabledhcp', 0);
		}
		else
		{
			setDisplay('enabledhcpsec', 1);
			if ( 1 == enabledhcpSel )
			{
				enabledhcpSel = 0;
				if ( svrList.indexOf('OTHER') >= 0 )
					setCheckContent('cb_enabledhcp', 0);
				else
					setCheckContent('cb_enabledhcp', 1);
			}
		}

	}

	function pppoeProxyShow()
	{
		pppbiShow();
	}

	function pppbiShow()
	{
		var mode;
		var linkMode;
		var svrList;

		mode = getSelectVal('wanMode');
		linkMode = getSelectVal('linkMode');
		svrList = getSelectVal('serviceList');

		if ( 'Route' == mode && 'linkPPP' == linkMode
		   && (svrList.indexOf('INTERNET') >= 0 || svrList.indexOf('OTHER') >= 0) )
			setDisplay('ppp_bi', 1);
		else
			setDisplay('ppp_bi', 0);
	}

	function ppp_dialMethodChg()
	{

	}
	
	var pvChanged = 0;//flag of ip version whether changed

	function CheckIpVersionState()
	{
		var vForm = document.ConfigForm;
		ipvChanged = 0;
		vForm.IPVersionValue.value = "IPv4";
		var vValue = getRadioVal("IpVersion");
		if(vForm.IPVersionValue.value != vValue){
			if(vForm.IPVersionValue.value == "IPv4")
				ipvChanged = 1;
			else if(vForm.IPVersionValue.value == "IPv6")
				ipvChanged = 2;
			else ipvChanged = 3;
		}
		vForm.IPVersionValue.value = vValue;
		
		with (getElById('ConfigForm'))
		{
			if(IdIpv6AddrType.value == "SLAAC")
				pppv6Mode.value = "No";
			else if(IdIpv6AddrType.value == "DHCP")
				pppv6Mode.value = "Yes";
			else
				pppv6Mode.value = "N/A";	
		}
		
	}
		
	function WanIndexConstruction(domain,WanName)
	{
		this.domain = domain;
		this.WanName = WanName;
	}
	
	function CheckWansActives()
	{

		var	nCurTemp = 0;
		var	vcurLinks = new Array(nEntryNum);
		for(var i=0; i<=nEntryNum; i++)
		{	
			vcurLinks[nCurTemp++] = new WanIndexConstruction(vEntryIndex[i], vEntryName[i]);
		}
		
		var	vObjRet = new Array(nCurTemp+1);
		for(var m=0; m<nCurTemp; m++)
		{
			vObjRet[m] = vcurLinks[m];
		}
		vObjRet[nCurTemp] = null;
		return vObjRet;
	}
	var	CurWan = CheckWansActives();
	var WanNameObjs;

	function WriteWanNameSelected()
	{
		var WanIDNums = CurWan;
		var nlength = WanIDNums.length-1;
		var i = 0;
		var isSel = 0;
		var gotopts = 0;
		if(nlength == 1) 
			document.ConfigForm.curSetIndex.value = WanIDNums[0].domain;
		
		WanNameObjs = new Array(nlength)
		for( i=0; i< nlength; i++)
		{
			WanNameObjs[i] = new WanNameObject(WanIDNums[i].domain, WanIDNums[i].WanName, IFIdxArray[i]);
		}

		with (getElById('wanId'))
		{
			for( i=0; i< WanNameObjs.length; i++)
			{
				var opt = new Option(WanNameObjs[i].IfaceName, WanNameObjs[i].IfaceDomain);
				if ( document.ConfigForm.curSetIndex.value == WanNameObjs[i].IfaceDomain )
				{
					opt.selected = true
					isSel = i;			
				}
				options.add ( opt );				
				gotopts = 1;
			}

			var optlast = new Option("<% multilang(LANG_CREATE_WAN_CONNECT);%>", -1);
			options.add ( optlast );
			if ( gotopts )
			{
				options[isSel].setAttribute('selected', 'true');
			}
			else
				options[0].setAttribute('selected', 'true');
		}
	}

	function getIFIdxvidDomain(domain)
	{
		var i = 0;

		for( i=0; i< WanNameObjs.length; i++)

		{
			if ( domain == WanNameObjs[i].IfaceDomain )
				return WanNameObjs[i].IfaceIndex;
		}

		return 1;
	}

	function WanNameObject(IFDomain, IFName, IFIdx)
	{
		this.IfaceDomain = IFDomain;
		this.IfaceName = IFName;
		this.IfaceIndex = IFIdx;
	}

	function v4v6BindCheck(curindex, v4BindIdx, v6BindIdx)
	{

		if ( ( curindex == v4BindIdx && (-1 == v6BindIdx ) )
			|| ( curindex == v4BindIdx && curindex == v6BindIdx )
			|| ( curindex == v6BindIdx && (-1 == v4BindIdx ) )
			|| ( curindex == v6BindIdx && curindex == v4BindIdx ) )
			return 1;

		return 0;

	}

	//type: 
	//0: Add action
	//1: Modify action
	function checkBandBoxStatus(type)
	{
	//lan
		var strCurBind = "";

		var aCurBindFlag = new Array(12);

		aCurBindFlag[0] = "No";
		if(aCurBindFlag[0] != "N/A")
		{
			aCurBindFlag[1] = "No";
			aCurBindFlag[2] = "No";
			aCurBindFlag[3] = "No";
			aCurBindFlag[4] = "No";
			aCurBindFlag[5] = "No";
			
			aCurBindFlag[8] = "N/A";
			for(k=0; k<12; k++)
			{
				strCurBind = strCurBind + aCurBindFlag[k] + ",";
			}
		}
		
		var strBindFlag = "";
		var nInterfaces = CurWan.length-1;
		var vForm = document.ConfigForm;
		var item;

		item = getElById('cb_bindlan1');
		if (item != null)
		{
			if(vForm.cb_bindlan1.checked)
				vForm.bindlan1.value = "Yes";
			else vForm.bindlan1.value = "No";
			strBindFlag = strBindFlag + vForm.bindlan1.value + ",";
		}

		item = getElById('cb_bindlan2');
		if (item != null)
		{
			if(vForm.cb_bindlan2.checked)
				vForm.bindlan2.value = "Yes";
			else vForm.bindlan2.value = "No";
			strBindFlag = strBindFlag + vForm.bindlan2.value + ",";
		}

		item = getElById('cb_bindlan3');
		if (item != null)
		{
			if(vForm.cb_bindlan3.checked)
				vForm.bindlan3.value = "Yes";
			else vForm.bindlan3.value = "No";
			strBindFlag = strBindFlag + vForm.bindlan3.value + ",";
		}

		item = getElById('cb_bindlan4');
		if (item != null)
		{
			if(vForm.cb_bindlan4.checked)
				vForm.bindlan4.value = "Yes";
			else vForm.bindlan4.value = "No";
			strBindFlag = strBindFlag + vForm.bindlan4.value + ",";
		}
#ifdef CONFIG_USER_SUPPORT_EXTERNAL_SWITCH		
		item = getElById('cb_bindlan5');
		if (item != null)
		{
			if(vForm.cb_bindlan5.checked)
				vForm.bindlan5.value = "Yes";
			else vForm.bindlan5.value = "No";
			strBindFlag = strBindFlag + vForm.bindlan5.value + ",";
		}
		
		item = getElById('cb_bindlan6');
		if (item != null)
		{
			if(vForm.cb_bindlan6.checked)
				vForm.bindlan6.value = "Yes";
			else vForm.bindlan6.value = "No";
			strBindFlag = strBindFlag + vForm.bindlan6.value + ",";
		}
		
		item = getElById('cb_bindlan7');
		if (item != null)
		{
			if(vForm.cb_bindlan7.checked)
				vForm.bindlan7.value = "Yes";
			else vForm.bindlan7.value = "No";
			strBindFlag = strBindFlag + vForm.bindlan7.value + ",";
		}
		
		item = getElById('cb_bindlan8');
		if (item != null)
		{
			if(vForm.cb_bindlan8.checked)
				vForm.bindlan8.value = "Yes";
			else vForm.bindlan8.value = "No";
			strBindFlag = strBindFlag + vForm.bindlan8.value + ",";
		}
#endif
	//wireless
		if(vForm.cb_bindwireless1.checked)
			vForm.bindwireless1.value = "Yes";
		else vForm.bindwireless1.value = "No";
		strBindFlag = strBindFlag + vForm.bindwireless1.value + ",";

		if(vForm.cb_bindwireless2.checked)
			vForm.bindwireless2.value = "Yes";
		else vForm.bindwireless2.value = "No";	
		strBindFlag = strBindFlag + vForm.bindwireless2.value + ",";

		if(vForm.cb_bindwireless3.checked)
			vForm.bindwireless3.value = "Yes";
		else vForm.bindwireless3.value = "No";	
		strBindFlag = strBindFlag + vForm.bindwireless2.value + ",";

		strBindFlag = strBindFlag + ",No,No,";
	//wireless 5g
		if(vForm.cb_bindwirelessac1.checked)
			vForm.bindwirelessac1.value = "Yes";
		else vForm.bindwirelessac1.value = "No";
		strBindFlag = strBindFlag + vForm.bindwirelessac1.value + ",";
		
		if(vForm.cb_bindwirelessac2.checked)
			vForm.bindwirelessac2.value = "Yes";
		else vForm.bindwirelessac2.value = "No";
		strBindFlag = strBindFlag + vForm.bindwirelessac2.value + ",";
		
		if(vForm.cb_bindwirelessac3.checked)
			vForm.bindwirelessac3.value = "Yes";
		else vForm.bindwirelessac3.value = "No";
		strBindFlag = strBindFlag + vForm.bindwirelessac3.value + ",";
		
		var aTemp1 = new Array();
		var aTemp2 = new Array();
		var aTemp3 = new Array();
		

		
		if(vBindStatus != "N/A")
		{
			aTemp1 = vBindStatus.split(',');
			aTemp2 = strBindFlag.split(',');
			aTemp3 = strCurBind.split(',');
			//check ip version;
			var strIpversion = vForm.IPVersionValue.value;//current ip version;

			if ( 'none' != getElement('dslite_1').style.display )
			{
				if (getCheckVal('cb_enabledslite') == 1)
						strIpversion = "IPv4/IPv6";
			}	

			
			
			for(var i=0; i<lan_interface_num; i++)

			{
				
				if((aTemp1[i] == "Yes") && (aTemp2[i] == "Yes"))
				{

					if (1 == type) // modify action
					{
		
						if ( ("IPv4" == strIpversion && vForm.curSetIndex.value == parseInt(aTemp1[(lan_interface_num*3)+2*i]))
							 || ("IPv6" == strIpversion && vForm.curSetIndex.value == parseInt(aTemp1[(lan_interface_num*3)+2*i+1]))
							 || ("IPv4/IPv6" == strIpversion && v4v6BindCheck(vForm.curSetIndex.value, parseInt(aTemp1[(lan_interface_num*3)+2*i]), parseInt(aTemp1[(lan_interface_num*3)+2*i+1]))) )
							continue;
					}					
					if((("IPv4" == strIpversion) && (0 == aTemp1[lan_interface_num+2*i])) || (("IPv6" == strIpversion) && (0 == aTemp1[lan_interface_num+2*i+1]))){				
						continue;
					}
						
					var strindex;
					if(i < total_lan_port_num)
					{
						strindex = i+1;
						alert("Lan" + strindex.toString() + "<% multilang(LANG_BINDING_BY_OTHER_INTERFACE);%>！");
					}
						
					else if(i >=wlan_start_index && i < (wlan_start_index+wlan_mbssid_num))
					{
						strindex = i - (wlan_start_index-1);
						alert("SSID" + strindex.toString() + "<% multilang(LANG_BINDING_BY_OTHER_INTERFACE);%>！");
					}
					else
					{
						strindex = i - (wlan_start_index+wlan_mbssid_num+1);
						alert("SSIDAC" + strindex.toString() + "<% multilang(LANG_BINDING_BY_OTHER_INTERFACE);%>！");
					}

					return false;
				}
			}	
		}
		return true;
	}

	function btnSave()
	{
		if(getCheckVal('del_con') == 1)
		{
			btnRemoveWanCnt();
			return;
		}
		
		if(CheckForm(1) == false)
			return false;			
		CheckIpVersionState();
		cb_enblServiceChange();
		EnableDHCPRealy();		
		
		var	vForm = document.ConfigForm;

		if(vForm.linkMode.value == "linkPPP")
		{
			DialMethodChange();
			setTextContent('pppManualStatus_Flag', 'disconnect');
		}
		vForm.Wan_Flag.value = "1";
		if(AddFlag == true){	
			vForm.OperatorStyle.value = "Add";//add new
			if(checkBandBoxStatus(0) == false)
				return false;
			vForm.WanCurrIFIdx.value = getMaxIFIdx();
		}
		else{
			vForm.OperatorStyle.value = "Modify";//modify
			if(checkBandBoxStatus(1) == false)
				return false;
		}
		//setDisable('btnRemoveCnt',1);
		setDisable('btnOK',1);
		//setDisable('btnAddCnt',1);
		vForm.submit();
	}

	function btnAddWanCnt()
	{
		if ((CurWan.length-1) >= 8)
		{
			alert("<% multilang(LANG_MAX_8_WAN_MSG);%>！");
			return;
		}
		if (AddFlag == true)
		{
			alert("<% multilang(LANG_PLEASE_SAVE_BEFORE_ADD);%>！");
			return;
		}
	
		AddFlag = true;
		$("#enableDisplay *").prop("disabled", false);
		resetTextContent();
		with (getElById('ConfigForm'))
		{
			setTextContent('pppoe_alivetime', 60);
			//AddOption(getElementByName('wanId'),-1,'新建WAN连接',true);
			//btnAddCnt.disabled = true;
			setSelectContent('linkMode', 'linkPPP');
			WriteIpModeList();

			//setSelectContent('serviceList','INTERNET');
			setTextContent('ConnectionFlag', "Connect_Keep_Alive");
			setCheckContent('cb_enblService',1);
			setSelectContent('wanMode',"Route");
			setSelectContent('bridgeMode', "IP_Bridged");

			lockObj('pppUserName',false);
			lockObj('pppPassword',false);
			lockObj('DialMethod',false);
			lockObj('pppTimeOut',false);
			lockObj('vlan',false);
			SelWanIndex = -1;
			enabledhcpSel = 1;
			WanModeChange();
			onChangeSvrList();
			setSelectContent('IpMode','PPPoE');
			IpModeChange();
			VLANModeChg();
			for (var i = 0; i < Ont.LanNum; i++)
			{
				var checkString = 'cb_bindlan' + (i+1);
				setCheckContent(checkString,0);
			}
			for (var i = 0; i < (Ont.SsidNum-1); i++)
			{
				checkString = 'cb_bindwireless' + (i+1);
				setCheckContent(checkString,0);
			}
			checkString = 'cb_bindwirelessac' + (1);
			setCheckContent(checkString,0);			
			setRadioContent('pdmode', 'Yes');
			//document.getElementById("table8").focus();
		}
	}

	function btnRemoveWanCnt()
	{
		if ((CurWan.length - 1) == 0)
		{
			alert("<% multilang(LANG_CANOT_DELETE_NO_WAN_CONN);%>！");
			return;
		}
		if (AddFlag == true)
		{
			alert("<% multilang(LANG_CANOT_DELETE_NO_APPLY_WAN);%>！");
			return;
		}
		if (confirm("<% multilang(LANG_WAN_TO_DELETE_WAN);%>？") == false)
			return;

		var	vForm = document.ConfigForm;
		vForm.Wan_Flag.value = "3";
		for(var i=0; i<(CurWan.length-1); i++)
		{
			if(CurWan[i].domain != vForm.curSetIndex.value)
			{
				vForm.afterdeleteFlag.value = CurWan[i].domain;
				break;
			}
		}
		//setDisable('btnRemoveCnt',1);
		setDisable('btnOK',1);
		//setDisable('btnAddCnt',1);
		vForm.OperatorStyle.value = "Del";
		vForm.submit();
	}

	function OnIPv6Changed()
	{
		with (getElById('ConfigForm'))
		{
			var linkstr = getSelectVal('linkMode');
			var AddrType = getSelectVal('IdIpv6AddrType');
			if (AddrType == 'SLAAC')
			{
				setDisplay('ipv6StaticTitle', 0);
				setDisplay('ipv6StaticSec', 0);
				setDisplay('TrIpv6Addr', 0);
				setDisplay('TrIpv6Dns1', 0);
				setDisplay('TrIpv6Dns2', 0);
				setDisplay('TrIpv6GatewayInfo', 0);
				setDisplay('TrIpv6Gateway', 0);
				ISPTypeValue.value = "0";
			}
			else if (AddrType == 'DHCP')
			{
				setDisplay('ipv6StaticTitle', 0);
				setDisplay('ipv6StaticSec', 0);
				setDisplay('TrIpv6Addr', 0);
				setDisplay('TrIpv6Dns1', 0);
				setDisplay('TrIpv6Dns2', 0);
				setDisplay('TrIpv6Gateway', 0); //iulian marked, not support yet
				setDisplay('TrIpv6GatewayInfo', 0); //iulian marked, not support yet
				ISPTypeValue.value = "0";
			}
			else if (AddrType == 'Static')
			{
				setDisplay('ipv6StaticTitle', 1);
				setDisplay('ipv6StaticSec', 1);
				setDisplay('TrIpv6Addr', 1);
				setDisplay('TrIpv6Dns1', 1);
				setDisplay('TrIpv6Dns2', 1);
				setDisplay('TrIpv6Gateway', 1);
				setDisplay('TrIpv6GatewayInfo', 0);
				ISPTypeValue.value = "1";
			}
			dsliteShow();
			pdEnableShow();
		}
	}
	function WriteIPv6List(index)
	{
		var vmode = new Array("No", "Yes", "N/A");
		var ctrl = getElById('IdIpv6AddrType');
		for(var i=0; i<ctrl.options.length;)
		{
			ctrl.removeChild(ctrl.options[i]);
		}
		if(index == 0)
		{
			var aMenu = new Array("SLAAC","DHCP");
			for(i=0; i<aMenu.length; i++)
			{
				ctrl.options.add(new Option(aMenu[i],aMenu[i]));
				if(vCurrentDHCPv6 == vmode[i])
				{
					document.ConfigForm.IdIpv6AddrType.selectedIndex = i;
				}
			}
		}
		else if(index == 1)
		{
			var aMenu = new Array("SLAAC","DHCP","Static");
			for(i=0; i<aMenu.length; i++)
			{
				ctrl.options.add(new Option(aMenu[i],aMenu[i]));
				if(vCurrentDHCPv6 == vmode[i])
				{
					document.ConfigForm.IdIpv6AddrType.selectedIndex = i;
				}
			}
		}
		else if(index == 2)
		{
			var aMenu = "Static";
			ctrl.options.add(new Option(aMenu,aMenu));
		}
		OnIPv6Changed();
	}
	
	function isTr069Configurable()
	{
		with (getElById('ConfigForm'))
		{
			var wanIdItem = getElement('wanId');

			if (serviceList.value == "TR069" || serviceList.value == "TR069_VOIP" ||
					serviceList.value == "TR069_INTERNET" || serviceList.value == "TR069_VOIP_INTERNET")
			{
				if(tr069Configurable==0 && wanIdItem.value != -1){
					$("#enableDisplay *").prop("disabled", true);
					//setDisplay('btnRemoveCnt', 0);
					setDisplay('btnOK', 0);
					setDisplay('btnCancel', 0);
				}
				else{
					$("#enableDisplay *").prop("disabled", false);
					//setDisplay('btnRemoveCnt', 1);
					setDisplay('btnOK', 1);
					setDisplay('btnCancel', 1);		
				}
			}
			else{
				$("#enableDisplay *").prop("disabled", false);
					//setDisplay('btnRemoveCnt', 1);
					setDisplay('btnOK', 1);
					setDisplay('btnCancel', 1);			
			}
		}
	}

	function WanIdChange()
	{
		AddFlag = false;
		if(getSelectVal('wanId') == -1)
		{
			btnAddWanCnt();
			return;
		}
		document.ConfigForm.Wan_Flag.value  = "2";
		//document.ConfigForm.curSetIndex.value = getSelectVal('wanId');	
		document.ConfigForm.curSetIndex.value = document.getElementById('wanId').selectedIndex;	//for IE.8
		//SelWanIndex = getSelectVal('wanId');
		SelWanIndex= document.getElementById('wanId').selectedIndex; //for IE.8
		LoadFrame();
	}

	function lockObj(objName, readST)
	{
		if ( null != getElById(objName) )
		{
			getElById(objName).readOnly = readST;
			getElById(objName).style.color = readST ? 'gray' : '';
		}
	}

</script>
<script language="javascript">
<% checkWrite("wan_mode_table"); %>

function viewList()
{
	with (document.forms[1])
	{
		var wan_mode = wan_mode_select.value;
		if (wan_mode == 0)
		{
			lan_port_tr.style.display = "table-row";
		}
		else
		{
			lan_port_tr.style.display = "none";
		}
	}

	return true;
}

function wan_mode_change()
{
	with (document.forms[1])
	{
		viewList();
	}
	return true;
}

function saveClick()
{
	with (document.forms[1])
	{
		if(current_pon_mode == wan_mode_select.value && wan_mode_select.value > 0){
			alert("<% multilang(LANG_CONFIG_DONT_CHANGE);%>!");
			return true;
		}
		if(current_pon_mode == wan_mode_select.value && wan_mode_select.value ==0 && current_ethwan_lan_port == lan_port_select.value){
			alert("<% multilang(LANG_CONFIG_DONT_CHANGE);%>!");
			return true;
		}
		wan_mode_cfg.value = wan_mode_select.value;
		wan_lan_port_cfg.value = lan_port_select.value;
	}
	if(confirm("<% multilang(LANG_LANWAN_CONFIG_CHANGE_NEED_REBOOT);%>?")==false)   
		return false;

	postTableEncrypt(document.forms[1].postSecurityFlag, document.forms[1]);
	document.forms[1].submit();
	return true;
}

function formLoad()
{
	with (document.forms[1])
	{
		var e = document.getElementById("wan_mode_select");
		setSelect(e, current_pon_mode);
		if (current_pon_mode == "0")
		{
			e = document.getElementById("lan_port_select");
			setSelect(e, current_ethwan_lan_port);
		}
		viewList();
	}
	return true;
}
</SCRIPT>

<script type="text/javascript">

Ont.CurMainMenu = "network";
Ont.CurSubMenu  = "wan";

<% initProductInfo(); %>

function WebInit()
{
	on_init();
	formLoad();
}

$(function() {
	if (window.top.location.href == window.location.href)
	{
		window.location.href = "/index.html";
		return;
	}

	$.each(Ont.MainMenu, function(mi, mv){
		if (mv.id == Ont.CurMainMenu)
		{
			/*
			if (mv.id == "help")
			{
				initHelpMenu(mv.submenu);
			}
			*/
			$.each(mv.submenu, function(smi, smv){
				if (smv.id == Ont.CurSubMenu)
				{
					if (!isSubMenuShow(smv))
					{
						window.top.location.href = "/admin/login.asp";
					}
					return false;
				}
			});
			return false;
		}
	});

	window.Ont.InitProvince();

	WriteMainMenu();
	WriteSubMenu();
	WebInit();
	initMainContent();

	$S("XWebPageName", Ont.CurSubMenu);
	$("#XForm").attr("action", "/boaform/admin/formEthernet_cmcc");

	setTimeout(function(){window.top.location.href = "logout.html";}, Ont.LogoutTimeout);
	
	$("#logout").click(function() {
		window.top.location.href = "logout.html";
	});
	$("#btn_cancel").click(function() {
		onCancel();
	});

	$("#login_username").html(Ont.CurUserName);
	$("#logout").html(Ont.StrLogout);
	//$("#ont_name").html(Ont.StrOntName);
	//$("#ont_model").html(Ont.StrOntModel.replace("/(^_*)|(_*$)/g", ""));

	$(".x_table tr:nth-child(even)").addClass("even");
	$(".x_table tr:nth-child(odd)").addClass("odd");
	var webdevicename=Ont.Webdevicename + "<% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY);%>";
	$("#device_name").html(webdevicename);
});

</script>
</head>
<body id="x_root_body">

<div id="header">
	<div id="logo"></div>
	<div id="header_info">
		<div id="dev_info"><% multilang(LANG_TERM_MODEL);%>：<span id="device_name"></span></div>
		<div id="user_info"><% multilang(LANG_WELCOME);%>，<span id="login_username">admin</span>
		<a href="#" id="logout"></a>
		</div>
	</div>
</div>

<div id="menu">
	<div id="main_menu"></div>
</div>

<div id="container">

<div id="nav">
	<div id="nav_header"></div>
	<div id="sub_menu"></div>
</div>

<div id="maincontent">

<div id="content">
<div id="errmessage" class="x_message"></div>

<script type="text/javascript">WriteMainTitle("Internet <% multilang(LANG_CONNECT);%>", "wan_connection");</script>
<div id="x_wan_connection" class="x_main_content">
<div class="x_sub_title">WAN <% multilang(LANG_BASIC_CONFIGURATION);%></div>
<div class="x_form_area">
<form id="ConfigForm" name="ConfigForm" method="post" action="/boaform/admin/formEthernet_cmcc">
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_CHOICE_CREATE_WAN_CONFIGURATION);%>。');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CONNECT_NAME);%>：</li>
          <input type="hidden" name="curSetIndex" value="1">
	      <input type="hidden" name="WanActive" value="Yes">
	      <input type="hidden" name="WanCurrIFIdx" value='1'>
		  <input type="hidden" name="wanName">
		<li class="x_form_input">
		<select onChange=WanIdChange()  name=wanId id='wanId' >		
		</select>
        <script language="JavaScript" type="text/javascript">
			WriteWanNameSelected();
		</script>	
		</li>
          <input type="hidden" name="Wan_Flag" value="0">
	      <input type="hidden" name="ConnectionFlag" value="N/A">
	      <input type="hidden" name="afterdeleteFlag" value="0">
	      <input type="hidden" name="OperatorStyle" value="Add">
	      <input type="hidden" name="dhcpv6pdflag" value="Yes">
	      <input type="hidden" name="pppManualStatus_Flag" value="N/A">
	</ul>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_DELETE_WAN_CONNECT);%>.');" onmouseout="$H();">
		<li class="x_form_caption">WAN<% multilang(LANG_CONNECT_DELETED);%>：</li>
		<li class="x_form_input"><input id="del_con" name="del_con" type="checkbox"><input name="hAction" id="hAction" type="hidden"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENABLE_CONNECT);%>.');" onmouseout="$H();">
		<li class="x_form_caption"> <% multilang(LANG_MAC_MAP_ENABLE);%>：</li>
		<li class="x_form_input">
            <input id=cb_enblService onclick=cb_enblServiceChange() type=checkbox name=cb_enblService checked>
            <input id=enblService type=hidden name="enblService">
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_SELECT);%><% multilang(LANG_LINK_MODE);%>.');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CHANNEL_MODE);%>：</li>
		<li class="x_form_input">
            <select id=con_mode onChange=WanModeSelect() name="wanMode" style="width: 60px;">
              <option value="Route" selected><% multilang(LANG_ROUTE);%>
              <option value="Bridge" ><% multilang(LANG_BRIDGE);%>
            </select>
		</li>
	</ul>
	<!-- linkMode -->
	<DIV id=divLink>
		<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_CONNECTION_TYPE1);%>:</li>
		<li class="x_form_input">
		<select id=linkMode onchange=linkModeSelect() name="linkMode">
			<option value="linkIP" ><% multilang(LANG_CONNECTION_BY_IPOE);%></option>
			<option value="linkPPP" ><% multilang(LANG_CONNECTION_BY_PPP);%></option>
		</select>
		<li>
		</ul>
	</DIV>
	<div id='ppp_bi' style="display: none;">
		<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ROUTE_BRIDGE_HYBRID_MODE);%>');" onmouseout="$H();">
			<li class="x_form_caption"><% multilang(LANG_ROUTE_BRIDGE_HYBRID_MODE);%></li>
			<li class="x_form_input">
				<input id='cb_enable_pppbi' type=checkbox name='cb_enable_pppbi' >
				<input id='enablepppbi' type=hidden name='enablepppbi'>
				<input id='pppbiUsed' type=hidden name='pppbiUsed'>
				<input id='pppbiDisabled' type=hidden name='pppbiDisabled' value='No'>
				<input type=hidden id='encodePppUserName' name='encodePppUserName' value="">
				<input type=hidden id='encodePppPassword' name='encodePppPassword' value="">	
			</li>
		</ul>
	</div>
	<DIV id=secNat>
		<ul class="x_form_line" onmouseover="$H('NAT <% multilang(LANG_CAPABILITY);%>.');" onmouseout="$H();">
			<li class="x_form_caption">Fullconenat：</li>
			<li class="x_form_input">
				<input id=cb_nat type=checkbox name=cb_nat onClick="EnableNatClick()" checked>
				<input id=nat type=hidden value="Enable" name="nat">
			</li>
		</ul>
	</DIV>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENABLE_LAN_DHCP);%>.');" onmouseout="$H();" id='enabledhcpsec'>
		<li class="x_form_caption"><% multilang(LANG_ENABLE_LAN_DHCP);%>：</li>
		<li class="x_form_input">
			<input id='cb_enabledhcp' type=checkbox name='cb_enabledhcp' checked>
            <input id='enable_dhcp' type=hidden name='enable_dhcp'>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_CHOICE_WAN_SERVICE_MODE);%>');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SERVICE_MODE);%>：</li>
		<li class="x_form_input">
            <SELECT id=serviceList onchange=onSelectSvrList() name='serviceList'>
            </SELECT>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENABLE_OR_NOT);%>VLAN');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_ENABLE);%>VLAN：</li>
		<li class="x_form_input">
		<select id='VLANMode' onChange="VLANModeChg()" size=1 name='VLANMode'>
            <option value="TAG" selected><% multilang(LANG_ENABLE);%>
            <option value="UNTAG"  ><% multilang(LANG_DISABLE);%>
        </select>
        </li>
	</ul>
	<div id='vlansec'>
		<ul class="x_form_line" onmouseover="$H('VLAN ID <% multilang(LANG_WLAN_SCHEDULE_APPLY);%>');" onmouseout="$H();">
			<li class="x_form_caption">VLAN ID<% multilang(LANG_WLAN_SCHEDULE_APPLY);%>：</li>
			<li class="x_form_input">
				<input name="vlan" id="vlan" maxlength="4" style="width: 60px;">
				  <input id=vlanId type=hidden name=vlanId value="No">
				  <input id=vlanUNTAG type=hidden name=vlanUNTAG value="4096">
				  <input id=vlanTRANSPARENT type=hidden name=vlanTRANSPARENT value="4097">
			</li>
		</ul>
	</div>
	<div id="mulvidsec">
		<ul class="x_form_line" onmouseover="$H('VLAN ID<% multilang(LANG_WLAN_SCHEDULE_APPLY);%>');" onmouseout="$H();">
			<li class="x_form_caption"><% multilang(LANG_MCAST_VLAN);%><% multilang(LANG_WLAN_SCHEDULE_APPLY);%>[1-4094]：</li>
			<li class="x_form_input">
				<input id="MulticastVID" name="MulticastVID" maxlength="4" size="8" value="-1" type="text">
				<input type="hidden" name="MulVIDUsed" value="No">
			</li>
		</ul>
	</div>
	<div id='priosec'>
		<ul class="x_form_line" onmouseover="$H('VLAN<% multilang(LANG_PRIORITY);%><% multilang(LANG_WLAN_SCHEDULE_APPLY);%>');" onmouseout="$H();">
			<li class="x_form_caption">802.1p<% multilang(LANG_PRIORITY);%><% multilang(LANG_WLAN_SCHEDULE_APPLY);%>：</li>
			<li class="x_form_input">
				<input id="cb_8021P" type=checkbox name="cb_8021P" onClick="Enable8021PClick()" checked>
				<input id=v8021PClick type=hidden name=v8021PClick value='Yes'>
				<input id=vlanPri type=hidden name=vlanPri value="No">
				<input id=vlanPriNone type=hidden name=vlanPriNone value="0">
				<input id="v8021P" name="v8021P" maxlength="1" style="width: 60px;">
			</li>
		</ul>
	</div>
	<DIV id=secBind>
		<input id=cb_bindflag type=hidden onclick=cb_bindflagChange() type=checkbox name="cb_bindflag" >
		<input id=bindflag type=hidden value="N/A" name="bindflag">
		<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_BINDING_PORT);%>.');" onmouseout="$H();">
			<li class="x_form_caption">LAN <% multilang(LANG_BINDING_PORT);%>：</li>
			<li class="x_form_input">
				<% ShowPortMapping(); %>
			</li>
		</ul>

		<div id="div_wifi_portbind">
			<div id="wlan_table_1">
			<ul class="x_form_line" onmouseover="$H('SSID <% multilang(LANG_BINDING_PORT);%>.');" onmouseout="$H();">
				<li class="x_form_caption">SSID <% multilang(LANG_BINDING_PORT);%>：</li>
				<li class="x_form_input">
					<SPAN id=secWireless1 style="display: none;">
						<input id=cb_bindwireless1  type=checkbox name=cb_bindwireless1 >
						<input id=bindwireless1 type=hidden value=0 name=bindwireless1>
						<label>SSID1 &nbsp;</label>
					</SPAN>
					<SPAN id=secWireless2 style="display: none;">
						<input id=cb_bindwireless2 type=checkbox name=cb_bindwireless2 >
						<input id=bindwireless2 type=hidden value=0 name=bindwireless2>
					<label>SSID2 &nbsp;</label>     
					</SPAN>
					<SPAN id=secWireless3 style="display: none;">
						<input id=cb_bindwireless3 type=checkbox name=cb_bindwireless3 >
						<input id=bindwireless3 type=hidden value=0 name=bindwireless3>
					<label>SSID3 &nbsp;</label>     
					</SPAN>
				</li>
			</ul>
			</div>
			<div id="wlan_table_2" style="display: none;">
				<ul class="x_form_line" onmouseover="$H('SSID <% multilang(LANG_BINDING_PORT);%>.');" onmouseout="$H();" >
					<li class="x_form_caption"></li>
					<li class="x_form_input">
						<SPAN id=secWirelessac1 style="float:left;">
							<input id=cb_bindwirelessac1 type=checkbox name=cb_bindwirelessac1 >
							<label>SSID5 &nbsp;</label>
							<input id=bindwirelessac1 type=hidden value=0 name=bindwirelessac1>
						</SPAN>
						<SPAN id=secWirelessac2 style="float:left;">
							<input id=cb_bindwirelessac2 type=checkbox name=cb_bindwirelessac2 >
							<label>SSID6 &nbsp;</label>
							<input id=bindwirelessac2 type=hidden value=0 name=bindwirelessac2>
						</SPAN>
						<SPAN id=secWirelessac3 style="float:left;">
							<input id=cb_bindwirelessac3 type=checkbox name=cb_bindwirelessac3 >
							<label>SSID7 &nbsp;</label>
							<input id=bindwirelessac3 type=hidden value=0 name=bindwirelessac3>
						</SPAN>
					</li>
				</ul>
			</div>
		</div>
	</DIV>
	<br><br>
	<DIV id="divIpVersion" style="display: block;">
		<div class="x_sub_title"><% multilang(LANG_PROTOCOL);%></div>
		<div class="x_form_area">
			<ul class="x_form_line" onmouseover="$H('WAN <% multilang(LANG_PROTOCOL);%>');" onmouseout="$H();">
				<li class="x_form_caption">WAN <% multilang(LANG_PROTOCOL);%>：</li>
				<li class="x_form_input">
					<select id="ip_ver" name="IpVersion" onclick="pdDefaultSel=1;IpVersionChange();MTUDispChange();">
					<option value="IPv4">IPV4</option>
					<option value="IPv6">IPV6 ONLY</option>
					<option value="IPv4/IPv6">IPV4&amp;IPV6</option>
				</select></li>
			</ul>
			<input type="hidden" name="IPVersionValue" value="IPv4/IPv6">
			<input type="hidden" name="ISPTypeValue" value="0">
		</div>
	</DIV>
	<DIV id=secLinkIP>
		<div id="secIpMode">
		<div class="x_sub_title">WAN IP <% multilang(LANG_INTERNET_OPERATION_MODE);%></div>
		<div class="x_form_area">
			<ul class="x_form_line" onmouseover="$H('WAN <% multilang(LANG_GET_IP_MODE_SELECT);%>');" onmouseout="$H();">
				<li class="x_form_caption">WAN IP <% multilang(LANG_MODE);%>：</li>
				<li class="x_form_input">
				<select id="IpMode" name="IpMode" onChange="IpModeChange();">
					<option value="DHCP" selected="selected">DHCP</option>
					<option value="PPPoE">PPPoE</option>
					<option value="Static">Static</option>
				</select>
				</li>
			</ul>
		</div>
		</div>
	</DIV>
	<div id="MTUsec">
		<div class="x_sub_title"></div>
		<div class="x_form_area">
			<ul class="x_form_line" onmouseover="$H('MTU');" onmouseout="$H();">
				  <li id='MIUDescrip' class="x_form_caption">MTU[1-1600]:</li>
				  <li class="x_form_input"><input id=MTU maxLength=4 size=5 name=MTU value="1500"></li>
			</ul>
		</div>
	</div>
	<DIV id=secRouteItems>
		<DIV id="secPppoeItems" style="display: none;">
			<div class="x_sub_title">PPPoE<% multilang(LANG_CONFIGURATION);%></div>
			<div class="x_form_area">
				<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_PLEASE_ENTER_USERNAME_FOR_THIS_ACCOUNT);%>.');" onmouseout="$H();">
					<li class="x_form_caption"><% multilang(LANG_LOGIN_ID);%>：</li>
					<li class="x_form_input"><input id="pppUserName" name="pppUserName" value="CMCCAdmin" style="width: 160px;" maxlength="32" onkeypress="return OnKeyPress(event, X_INPUT_ID);" type="text"></li>
				</ul>
				<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENTER_PASSWORD);%>');" onmouseout="$H();">
					<li class="x_form_caption"><% multilang(LANG_PASSWORD);%>：</li>
					<li class="x_form_input">
					<input id="pppPassword" name="pppPassword" value="" style="width: 160px;" maxlength="15" onkeypress="return OnKeyPress(event, X_INPUT_ID);" type="password">
					<input id="pppServerName" style="display: none;"  maxLength=63 size=15 name=pppServerName>
					</li>
				</ul>
				<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%>Keep alive<% multilang(LANG_WLAN_SCHEDULE_TIME);%>');" onmouseout="$H();">
					<li class="x_form_caption">Keep alive time ：</li>
					<li class="x_form_input"><input id="pppoe_alivetime" name="pppoe_alivetime" style="width: 60px;" maxlength="2" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text">&nbsp;(5~60)<% multilang(LANG_SECONDS);%></li>
				</ul>
				<div id="pppoe_type" <%checkWrite("web_pppoe_type_enable"); %> >
				<ul class="x_form_line" onmouseover="$H('PPPoE<% multilang(LANG_CHOICE_MODE);%>');" onmouseout="$H();">
					<li class="x_form_caption">PPPoE<% multilang(LANG_MODE);%>：</li>
					<li class="x_form_input"><select id="DialMethod" name="DialMethod">
						<option value="Auto" selected="selected"><% multilang(LANG_AUTO_DIAG);%></option>
						<option value="OnDemand"><% multilang(LANG_DIAG_ON_DEMAND);%></option>
						<option value="Manual"><% multilang(LANG_DIAG_ON_MANUAL);%></option>
					</select></li>
				</ul>
				</div>
				<div id="pppoe_demand" style="display: none;">
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_DIAG_ON_DEMAND);%><% multilang(LANG_TIME);%>');" onmouseout="$H();">
						<li class="x_form_caption"><% multilang(LANG_DIAG_ON_DEMAND);%><% multilang(LANG_TIME);%>：</li>
						<li class="x_form_input"><input id="pppTimeOut" name="pppTimeOut" value="180" style="width: 160px;" maxlength="15" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text"></li>
					</ul>
				</div>
				<div id="secManualDial" style="display: none;">
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_DIAG_ON_MANUAL);%>');" onmouseout="$H();">
						<li class="x_form_caption"></li>
						<li class="x_form_input">
						<input name="btn_dial_pppoe" id="btn_dial_pppoe" style="width: 90px;" value="<% multilang(LANG_LINK_UP);%>" type="button">
						<input name="btn_down_pppoe" id="btn_down_pppoe" style="width: 90px;" value="<% multilang(LANG_LINK_DOWN);%>" type="button">
						<input id="dialAction" name="dialAction" type="hidden">
						</li>
					</ul>
					<input type="hidden" name="pppv6Mode" value="0">
				</div>
			</div>
		</DIV>


		<div id="div_wan_dhcp" style="display:none">
			<div class="x_sub_title">DHCP<% multilang(LANG_CONFIGURATION);%></div>
				<div class="x_form_area">
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_SELECT);%>Option 60 ValueMode');" onmouseout="$H();">
						<li class="x_form_caption">Option 60 ValueMode：</li>
						<li class="x_form_input"><select id="opt60_mode" name="opt60_mode">
							<option value="2" selected="selected">2</option>
							<option value="3">3</option>
						</select></li>
					</ul>
				</div>

		</div>

		<DIV id="secStaticItems" style="display:none">

			<div class="x_sub_title"><% multilang(LANG_STATIC_IP);%><% multilang(LANG_CONFIGURATION);%></div>
			<div class="x_form_area">
				<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%><% multilang(LANG_STATIC_IP);%>.');" onmouseout="$H();">
					<li class="x_form_caption"><% multilang(LANG_STATIC_IP);%>:</li>
					<li class="x_form_input"><input id="wanIpAddress" name="wanIpAddress" style="width: 120px;" maxlength="15" type="text"></li>
				</ul>
				<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_ENTER_SUBNET_MASK);%>.');" onmouseout="$H();">
					<li class="x_form_caption"><% multilang(LANG_SUBNET_MASK);%>:</li>
					<li class="x_form_input"><input id="wanSubnetMask" name="wanSubnetMask" style="width: 120px;" maxlength="15" type="text"></li>
				</ul>
				<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%><% multilang(LANG_GATEWAY);%>');" onmouseout="$H();">
					<li class="x_form_caption"><% multilang(LANG_GATEWAY);%>：</li>
					<li class="x_form_input"><input id="defaultGateway" name="defaultGateway" style="width:120px;" maxlength="15" type="text"></li>
				</ul>
				<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%><% multilang(LANG_PRIMARY_DNS);%>');" onmouseout="$H();">
					<li class="x_form_caption"><% multilang(LANG_PRIMARY_DNS);%>：</li>
					<li class="x_form_input"><input id="dnsPrimary" name="dnsPrimary" style="width: 120px;" maxlength="15" type="text"></li>
				</ul>
				<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%><% multilang(LANG_SECONDARY_DNS);%>');" onmouseout="$H();">
					<li class="x_form_caption"><% multilang(LANG_SECONDARY_DNS);%>：</li>
					<li class="x_form_input"><input id="dnsSecondary" name="dnsSecondary" style="width:120px;" maxlength="15" type="text"></li>
				</ul>
			</div>
		</DIV>

		<DIV id="secIPv6Div" style="display:none">
			<div id="div_ipv6_dhcp">
				<div class="x_sub_title">WAN IPV6<% multilang(LANG_CONFIGURATION);%></div>
				<div class="x_form_area">
					<div id="TrIpv6AddrType">
						<ul class="x_form_line" onmouseover="$H('dhcp6c_tip');" onmouseout="$H();">
							<li class="x_form_caption">IPV6<% multilang(LANG_CHOICE_MODE);%>：</li>
							<li class="x_form_input">
								<select id="IdIpv6AddrType" name="IdIpv6AddrType" onChange="pdDefaultSel=1;OnIPv6Changed();">
									<option value="SLAAC" selected="selected">SLAAC</option>
									<option value="DHCP">DHCPV6</option>
									<option value="Static">Static</option>
								</select>
							</li>
						</ul>
					</div>
					<div id=PDEnableSec  style="display: none;">
						<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%>IPV6<% multilang(LANG_SECONDARY_DNS);%>');" onmouseout="$H();">
							<li class="x_form_caption">PD<% multilang(LANG_MAC_MAP_ENABLE);%>：</li>
							<li class="x_form_input">
							<input id="cb_enabledpd" name="cb_enabledpd" onclick='cb_pdEnableChange()' type=checkbox>
							<input id='enablepd' type=hidden name='enablepd'>
							<input id='PDUsed' type=hidden name='PDUsed'>
							<input id='PDDisabled' type=hidden name='PDDisabled' value='No'>
							</li>
						</ul>
					</div>

					<div id='pdmode_1'>
						<ul class="x_form_line" onmouseover="$H();" onmouseout="$H();">
							<li class="x_form_caption">IPV6<% multilang(LANG_PREFIX_MODE1);%>：</li>
							<li class="x_form_input">
								<input onclick='pdmodeChange()' type=radio value="Yes" name="pdmode" checked>
								Auto&nbsp;&nbsp;
								<input onclick='pdmodeChange()' type=radio value="No" name="pdmode" >
								Manual&nbsp;&nbsp;
								<input id='pdmodeUsed' type=hidden name='pdmodeUsed'>
								<input id='pdmodeDisabled' type=hidden name='pdmodeDisabled' value='No'>
								<input id='pdmodeAuto' type=hidden name='pdmodeAuto' value='PrefixDelegation'>
								<input id='pdmodeStatic' type=hidden name='pdmodeStatic' value='Static'>
								<input id='pdmodeNone' type=hidden name='pdmodeNone' value='None'>
							</li>
						</ul>
					</div>
					<ul class="x_form_line" style="display:none" onmouseover="$H('DHCPV6<% multilang(LANG_CHOICE_MODE);%>');" onmouseout="$H();">
						<li class="x_form_caption"> DHCPV6<% multilang(LANG_CHOICE_MODE);%>: </li>
						<li class="x_form_input"><select id="dhcpv6_ver" name="dhcpv6_ver">
							<option value="0" selected="selected">Option Prefix</option>
							<option value="1">No Option Prefix</option>
							<option value="2">32bits Prefix length</option>
						</select></li>
					</ul>
					<!--<ul class="x_form_line" style="display:none" onmouseover="$H('子前缀');" onmouseout="$H();">
						<li class="x_form_caption">子前缀掩码：</li>
						<li class="x_form_input">
							<input type="text" id="child_prefix_bits" name="child_prefix_bits" style="width: 240px;" maxlength="64" onkeypress="return OnKeyPress(event, X_INPUT_IPV6)"/>
						</li>
					</ul>-->
				</div>
			</div>

			<div class="x_sub_title"  style="display: none;" id=ipv6StaticTitle>IPv6<% multilang(LANG_STATIC);%></div>
			<div class="x_form_area" style="display: none;" id=ipv6StaticSec>
				<div id=TrIpv6Addr>
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%>IPV6<% multilang(LANG_STATIC);%>.');" onmouseout="$H();">
						<li class="x_form_caption"><% multilang(LANG_IPV6_ADDRESS);%>:</li>
						<li class="x_form_input">
						<input id="IdIpv6Addr" name="IdIpv6Addr" style="width: 120px;" maxlength="64" type="text"> &nbsp;/
						<input id="IdIpv6PrefixLen" name="IdIpv6PrefixLen" style="width: 120px;" maxlength="64" type="text"
						</li>
					</ul>	
				</div>
				<div id="pdmode_2">
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%><% multilang(LANG_STATIC_IPV6_ADDR_PREFIX);%>.');" onmouseout="$H();">
						<li class="x_form_caption">IPV6<% multilang(LANG_MAPE_BMR_LOCAL_IPV6_PREFIX);%>:</li>
						<li class="x_form_input"><input id="pdprefix" name="pdprefix" style="width: 120px;" maxlength="64" type="text"></li>
					</ul>
				</div>
				<div id=TrIpv6Gateway>
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%><% multilang(LANG_IPV6_GATEWAY);%>');" onmouseout="$H();">
						<li class="x_form_caption"><% multilang(LANG_IPV6_GATEWAY);%>：</li>
						<li class="x_form_input"><input id="IdIpv6Gateway" name="IdIpv6Gateway" style="width:120px;" maxlength="64" type="text"></li>
					</ul>
				</div>
				<div id="pdmode_3">
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%><% multilang(LANG_PREFIX_PERFERR_TIME);%>');" onmouseout="$H();">
						<li class="x_form_caption"><% multilang(LANG_PREFIX_PERFERR_TIME);%>：</li>
						<li class="x_form_input">
							<input type="text" id="pdprefixptime" name="pdprefixptime" value="" style="width:120px;" maxlength="8" />
							<strong style="COLOR: #ff0033">*</STRONG>[600 - 4294967295 s] 
						</li>
					</ul>
				</div>
				<div id='pdmode_4'>
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%><% multilang(LANG_PREFIX_VALID_TIME);%>');" onmouseout="$H();">
						<li class="x_form_caption"><% multilang(LANG_PREFIX_VALID_TIME);%>：</li>
						<li class="x_form_input">
							<input type="text" id="pdprefixvtime" name="pdprefixvtime" value="" style="width:120px;" maxlength="8" />
							<strong style="COLOR: #ff0033">*</STRONG>[600 - 4294967295 s]
						</li>
					</ul>
				</div>
				<div id=TrIpv6GatewayInfo>
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%><% multilang(LANG_IPV6_GATEWAY);%>');" onmouseout="$H();">
						<li class="x_form_caption">(<% multilang(LANG_GET_IPV6_DEFAULT_GW_EMPTY);%>)</li>
						<li class="x_form_input"></li>
					</ul>
				</div>
				<div id=TrIpv6Dns1>
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%>IPV6<% multilang(LANG_PRIMARY_DNS);%>');" onmouseout="$H();">
						<li class="x_form_caption">IPV6<% multilang(LANG_PRIMARY_DNS);%>：</li>
						<li class="x_form_input"><input id="IdIpv6Dns1" name="IdIpv6Dns1" style="width: 120px;" maxlength="64" type="text"></li>
					</ul>
				</div>
				<div id=TrIpv6Dns2>
					<ul class="x_form_line" onmouseover="$H('<% multilang(LANG_IMPORT);%>IPV6<% multilang(LANG_SECONDARY_DNS);%>');" onmouseout="$H();">
						<li class="x_form_caption">IPV6<% multilang(LANG_SECONDARY_DNS);%>：</li>
						<li class="x_form_input"><input id="IdIpv6Dns2" name="IdIpv6Dns2" style="width:120px;" maxlength="64" type="text"></li>
					</ul>
				</div>
			</div>

			<div id="div_dslite">
				<div class="x_sub_title">DS-LITE<% multilang(LANG_CAPABILITY);%></div>
				<div class="x_form_area">
					<div id="dslite_1">
						<ul class="x_form_line" onmouseover="$H('DS-LITE<% multilang(LANG_CAPABILITY);%>');" onmouseout="$H();">
							<li class="x_form_caption">DS-LITE<% multilang(LANG_CAPABILITY);%>：</li>
							<li class="x_form_input">
								<input id="cb_enabledslite" name="cb_enabledslite" type="checkbox" onclick=cb_enabledsliteChange()>
								<input id='enabledslite' type=hidden name='enabledslite'>
								<input id='dsliteUsed' type=hidden name='dsliteUsed'>
								<input id='dsliteDisabled' type=hidden name='dsliteDisabled' value='No'>
							</li>
						</ul>
					</div>
					<div id='dslite_2'>
						<ul class="x_form_line" onmouseover="$H('DS-LITE <% multilang(LANG_MODE);%>');" onmouseout="$H();">
							<li class="x_form_caption">DS-LITE <% multilang(LANG_MODE);%>：</li>
							<li class="x_form_input">
								<select id="dslitemode" name="dslitemode" onclick='dslitemodeChange()'>
									<option value="0" selected="selected"><% multilang(LANG_AUTO);%></option>
									<option value="1"><% multilang(LANG_MANUAL);%></option>
								</select>
								<input id="aftr_endpoint" name="aftr_endpoint" style="width: 200px; display: none;" maxlength="128" type="text">
							</li>
						</ul>
					</div>
					<div id="dslite_3">
						<ul class="x_form_line" onmouseover="$H('DS-Lite<% multilang(LANG_SERVER1);%>');" onmouseout="$H();">
							<li class="x_form_caption">DS-Lite<% multilang(LANG_SERVER1);%>：</li>
							<li class="x_form_input">
								<input id='dsliteaddress' maxLength=39 size=36 name='dsliteaddress' value="">
							</li>
						</ul>
					</div>	
				</div>
			</div>
		</DIV>
	</DIV>
	<!-- DHCP RELAY -->
	<DIV id=secbridgeDhcprelay style="display: none">
		<input id=cb_dhcprelay type=checkbox name=cb_dhcprelay onClick="EnableDHCPRealy()" >
		<input type="hidden" name="dhcprelay" value="No">
	</DIV>
	<!-- 桥类型 -->
	<DIV id=secBridgeType style="display: none">
		<select id=bridgeMode name="bridgeMode">
			<option value="PPPoE_Bridged" >PPPoE_Bridged</option>
			<option value="IP_Bridged" >IP_Bridged</option>
		</select>
	</DIV>
	<!-- 使能IGMP Proxy -->
	<DIV id=secIgmp style="display: none">
		<input id=cb_enblIgmp type=checkbox name="cb_enblIgmp" >
		<input id=enblIgmp type=hidden value="No" name=enblIgmp>
	</DIV>
</div>

<input type="hidden" name="submit-url" value="/wan.asp">
<div id="div_save" class="x_form_save">
	<input id=btnOK class="btn_save" value="<% multilang(LANG_CONFIRM);%>" type="button" onclick="btnSave();">
	<input  id=btnCancel class="btn_cancel" value="<% multilang(LANG_CANCEL);%>" type="button" onclick="onCancel();">
</div>
<script type="text/javascript">
	if(getSelectVal('wanId') == -1)
	{
		btnAddWanCnt();
	}
</script>
</form>

</div>




<script type="text/javascript">WriteMainTitle("LAN/WAN<% multilang(LANG_SWAP);%>", "wan_mode");</script>
<div id="x_wan_mode" class="x_main_content">
<div class="x_sub_title">LAN/WAN<% multilang(LANG_SWAP);%></div>
<div class="x_form_area">
<form action="/boaform/formWANMode" method="POST" name="formWANMode">
	
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_UPLINK_MODE);%></li>
		<li class="x_form_input">
			<select name='wan_mode_select' id='wan_mode_select' onChange='wan_mode_change()'>
			<script language="javascript">
				var i = 0;
				for (i = 0; i < WANModeList.length; i++)
				{
					document.write("<option value=\"" + WANModeList[i] + "\">" + WANModeName[i] + "</option>");
				}
			</script>
			</select>
		</li>
	</ul>
	<div id="lan_port_tr">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CHOICE_LAN_CONNECT);%></li>
		<li class="x_form_input">
			<select name='lan_port_select' id='lan_port_select'>
			<script language="javascript">
				var i = 0;
				for (i = 0; i < WANLanList.length; i++)
				{
					document.write("<option value=\"" + WANLanList[i] + "\">" + WANLanName[i] + "</option>");
				}
			</script>
			</select>
		</li>
	</ul>
	</div>
	<div class="x_form_save">
		<input type="button" class="btn_save" value="<% multilang(LANG_CONFIRM);%>" onClick="return saveClick()">
		<input type="hidden" name="wan_mode_cfg" value="0">
		<input type="hidden" name="wan_lan_port_cfg" value="0">
		<input type="hidden" value="/wan.asp" name="submit-url">
		<input type="hidden" name="postSecurityFlag" value="">
	</div>
</form>
</div>
</div>





</div> <!-- end of div[content] -->

</div>
</div>





</body></html>
