<% cmccEnterpriseHtmlCommonHead(); %>
<style type="text/css">

.x_table1 {
	border-collapse: collapse;
	border: 1px solid #888888;
	width: 580px;
	font-size: 14px;
	vertical-align: middle;
}

.x_table1 tr {
	height: 24px;
	vertical-align: middle;
}

.x_table1 th {
	border: 1px solid #888888;
	background-color: #DEEAF9;
}

.x_table1 .x_td1 {
	border: 1px solid #aaaaaa;
	background-color: #efefef;
	font-weight:bold;
	text-align: left;
	vertical-align: middle;
}

.x_table1 .x_td1c {
	border: 1px solid #aaaaaa;
	background-color: #efefef;
	font-weight:bold;
	text-align: center;
	vertical-align: middle;
}

.x_table1 .hdb {
	border: 1px solid #aaaaaa;
	background-color: #efefef;
	text-align: left;
	vertical-align: middle;
}
.x_table1 .hdt {
	border: 1px solid #aaaaaa;
	text-align: left;
	vertical-align: middle;
}

.x_table1 .x_td2 {
	border: 1px solid #aaaaaa;
	text-align: right;
	vertical-align: middle;
}

.x_table1 .x_td3 {
	border: 1px solid #aaaaaa;
	text-align: left;
	vertical-align: middle;
}

.x_table1 .x_td3c {
	border: 1px solid #aaaaaa;
	text-align: center;
	vertical-align: middle;
}

.x_table1 td span {
	margin-left: 40px;
}

</style>
<link rel="stylesheet" href="style/theme.blue.min.css">
<script type="text/javascript" src='js/jquery.tablesorter.js'></script>
<script type="text/javascript">
setTimeout(function(){location.reload()},5000);  //refresh every 5 seconds
Ont.CurMainMenu = "status";
Ont.CurSubMenu  = "laninfo";

var rcs = new Array();
<% wlStatsList_24G(); %>
<% wlStatsList_5G(); %>
var wlDefChannel=new Array();
var wlan_root_interface_up = new Array();
<% wlan_interface_status_24G(); %>
<% wlan_interface_status_5G(); %>
var Band2G5GSupport=new Array();
var wlan_parm = new Array();
<% wlStatus_parm_24G(); %>
<% wlStatus_parm_5G(); %>
var wlan_num = <% checkWrite("wlan_num"); %>;
var wlan_module_enable = <% checkWrite("wlan_module_enable"); %>;

var ethers = new Array();
var dhcp = new Array();
var clts = new Array();
<% E8BPktStatsList(); %>
<% E8BLanDevList(); %>
var EthInfo = {
	EthIpAddr			: "",
	EthMacAddr			: "",
	Ipv6LinkAddr		: "",
};

$(function() {

	// initial sort set using sortList option
	$(".table1").tablesorter({
		theme : 'blue',
		// sort on the first column and second column in ascending order
		sortList: [[1,0]],
	});

	// initial sort set using data-sortlist attribute (see HTML below)
	$(".table2").tablesorter({
		theme : 'blue',
		widgets: ['zebra', 'staticRow']
	});

});
//global value

<% initProductInfo(); %>

 EthInfo.EthIpAddr="<% getInfo("lan-ip"); %>";

 EthInfo.EthMacAddr="<% getInfo("lan-mac"); %>";

 EthInfo.Ipv6LinkAddr="<% getInfo("ip6_ll_no_prefix"); %>";

function WebInit()
{
	if(Ont.CurLoginUser == 1)
	{
		$("#usb_state").hide();
	}
	
	$("#btn_save").hide();
	$("#btn_cancel").hide();

	if (lsteth.rows) {
		while (lsteth.rows.length > 2)
			lsteth.deleteRow(2);
	}
	if (lsteth_5G.rows) {
		while (lsteth_5G.rows.length > 2)
			lsteth_5G.deleteRow(2);
	}

	for (var i = 0; i < rcs.length; i++)
	{
		if(i < rcs.length/2)
		{
			var row = lsteth.insertRow(i + 2);

			row.nowrap = true;
			//row.style.verticalAlign = "top";
			row.style.textAlign = "center";
			row.className = "tr";

			var cell = row.insertCell(0);
			cell.className = "x_td1c";
			cell.innerHTML = "SSID"+(i+1);
			cell = row.insertCell(1);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].rx_bytes;
			cell = row.insertCell(2);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].rx_packets;
			cell = row.insertCell(3);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].rx_errors;
			cell = row.insertCell(4);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].rx_dropped;
			cell = row.insertCell(5);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].tx_bytes;
			cell = row.insertCell(6);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].tx_packets;
			cell = row.insertCell(7);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].tx_errors;
			cell = row.insertCell(8);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].tx_dropped;
		}
		else
		{
			var row_5G = lsteth_5G.insertRow(i - 2);

			row_5G.nowrap = true;
			//row_5G.style.verticalAlign = "top";
			row_5G.style.textAlign = "center";
			row_5G.className = "tr";

			var cell = row_5G.insertCell(0);
			cell.className = "x_td1c";
			cell.innerHTML = "SSID"+(i+1);
			cell = row_5G.insertCell(1);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].rx_bytes;
			cell = row_5G.insertCell(2);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].rx_packets;
			cell = row_5G.insertCell(3);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].rx_errors;
			cell = row_5G.insertCell(4);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].rx_dropped;
			cell = row_5G.insertCell(5);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].tx_bytes;
			cell = row_5G.insertCell(6);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].tx_packets;
			cell = row_5G.insertCell(7);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].tx_errors;
			cell = row_5G.insertCell(8);
			cell.className = "x_td3c";
			cell.innerHTML = rcs[i].tx_dropped;
		}
	}
	
	if (wl_settings.rows) {
		while (wl_settings.rows.length > 1)
			wl_settings.deleteRow(1);
	}
	if (wl_settings_5G.rows) {
		while (wl_settings_5G.rows.length > 1)
			wl_settings_5G.deleteRow(1);
	}
	
	var len = 0;
	for (var i = 0; i < wlan_parm.length; i++)
	{
		if(i < wlan_parm.length/2)
		{
			var row = wl_settings.insertRow(len + 1);

			row.nowrap = true;
			//row.style.verticalAlign = "top";
			row.style.textAlign = "center";

			var cell = row.insertCell(0);
			cell.className = "x_td1c";
			cell.innerHTML = "SSID" + wlan_parm[i].ssid_idx;
			cell = row.insertCell(1);
			cell.className = "x_td3c";
			cell.innerHTML = wlan_parm[i].disabled?"<% multilang(LANG_ELINK_DISABLE); %>":"<% multilang(LANG_ELINK_ENABLE); %>";
			cell = row.insertCell(2);
			cell.className = "x_td3c";
			cell.innerHTML = wlan_parm[i].ssid;
			cell = row.insertCell(3);
			cell.className = "x_td3c";
			cell.innerHTML = (wlan_parm[i].encrypt_state) ? "<% multilang(LANG_ELINK_ENABLE); %>": "<% multilang(LANG_UNCONFIGURED); %>";
			//cell = row.insertCell(3);
			//cell.innerHTML = wlan_parm[i].auth_mode;
			//cell = row.insertCell(4);
			//cell.innerHTML = wlan_parm[i].encrypt_mode;
		}
		else
		{
			var row_5G = wl_settings_5G.insertRow(len - 3);

			row_5G.nowrap = true;
			//row_5G.style.verticalAlign = "top";
			row_5G.style.textAlign = "center";

			var cell = row_5G.insertCell(0);
			cell.className = "x_td1c";
			cell.innerHTML = "SSID" + wlan_parm[i].ssid_idx;
			cell = row_5G.insertCell(1);
			cell.className = "x_td3c";
			cell.innerHTML = wlan_parm[i].disabled?"<% multilang(LANG_ELINK_DISABLE); %>":"<% multilang(LANG_ELINK_ENABLE); %>";
			cell = row_5G.insertCell(2);
			cell.className = "x_td3c";
			cell.innerHTML = wlan_parm[i].ssid;
			cell = row_5G.insertCell(3);
			cell.className = "x_td3c";
			cell.innerHTML = (wlan_parm[i].encrypt_state) ? "<% multilang(LANG_ELINK_ENABLE); %>": "<% multilang(LANG_UNCONFIGURED); %>";
			//cell = row_5G.insertCell(3);
			//cell.innerHTML = wlan_parm[i].auth_mode;
			//cell = row_5G.insertCell(4);
			//cell.innerHTML = wlan_parm[i].encrypt_mode;
		}
		len ++;
	}
	$("#ethipaddr").html(EthInfo.EthIpAddr);
	$("#ethmacaddr").html(EthInfo.EthMacAddr);
	$("#ipv6linkaddr").html(EthInfo.Ipv6LinkAddr); 
	//RecalcHelpHeight();
}

function FreshTable()
{
	if (lstdhcp.rows) {
		while (lstdhcp.rows.length > 1)
			lstdhcp.deleteRow(1);
	}

	for (var i = 0; i < dhcp.length; i++) {
		var row = lstdhcp.insertRow(i + 1);

		row.nowrap = true;
		row.style.verticalAlign = "top";
		row.style.textAlign = "center";

		var cell = row.insertCell(0);
		cell.className = "x_td2";
		cell.innerHTML = dhcp[i].devname;
		cell = row.insertCell(1);
		cell.className = "x_td2";
		cell.innerHTML = dhcp[i].macAddr;
		cell = row.insertCell(2);
		cell.className = "x_td2";
		cell.innerHTML = dhcp[i].ipAddr;
		cell = row.insertCell(3);
		cell.className = "x_td2";
		cell.innerHTML = dhcp[i].onlineTime;
		cell = row.insertCell(4);
		cell.className = "x_td2";
		cell.innerHTML = dhcp[i].liveTime;
	}

	RecalcDynamicTableHeight("DhcpInfoTable");
}


function FreshLaninfo()
{

	if (lsteth1.rows) {
		while (lsteth1.rows.length > 2)
			lsteth1.deleteRow(2);
	}

	for (var i = 0; i < ethers.length; i++) {
		var row = lsteth1.insertRow(i + 2);

		row.nowrap = true;
		row.style.verticalAlign = "top";
		row.style.textAlign = "center";

		var cell = row.insertCell(0);
		cell.className = "x_td1";
		cell.innerHTML = ethers[i].ifname;
		cell = row.insertCell(1);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].rx_bytes;
		cell = row.insertCell(2);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].rx_packets;
		cell = row.insertCell(3);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].rx_errors;
		cell = row.insertCell(4);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].rx_dropped;
		cell = row.insertCell(5);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].tx_bytes;
		cell = row.insertCell(6);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].tx_packets;
		cell = row.insertCell(7);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].tx_errors;
		cell = row.insertCell(8);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].tx_dropped;
	}

	if (lstlan.rows) {
		while (lstlan.rows.length > 1)
			lstlan.deleteRow(1);
	}

	for (var i = 0; i < clts.length; i++) {
		var row = lstlan.insertRow(i + 1);

		row.nowrap = true;
		row.style.verticalAlign = "top";
		row.style.textAlign = "center";

		var cell = row.insertCell(0);
		cell.className = "x_td2";
		cell.innerHTML = clts[i].ipAddr;
		cell = row.insertCell(1);
		cell.className = "x_td2";
		cell.innerHTML = clts[i].macAddr;
		cell = row.insertCell(2);
		cell.className = "x_td2";
		cell.innerHTML = clts[i].devType;
	}
	RecalcDynamicTableHeight("LanInfoTable");
}

function FreshUsbTable()
{
	RecalcDynamicTableHeight("UsbInfoBindTable");
}

</script>

<script type="text/javascript">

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
	$("#XForm").attr("action", "/GponForm/" + Ont.CurSubMenu + "_Form");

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
	var webdevicename=Ont.Webdevicename + "<% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %>";
	$("#device_name").html(webdevicename);
});

function onCancel()
{
	window.location.reload();
}

</script>
</head>
<body id="x_root_body">

<div id="header">
	<div id="logo"></div>
	<div id="header_info">
		<div id="dev_info"><% multilang(LANG_TERM_MODEL); %><span id="device_name"></span></div>
		<div id="user_info"><% multilang(LANG_WELCOME); %><span id="login_username">admin</span>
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

<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />


<script type="text/javascript">WriteMainTitle("WLAN<% multilang(LANG_INTERFACE_STATUS); %>", "wlan_info");</script>
<div id="x_wlan_info" class="x_main_content">

<div class="x_sub_title">WLAN<% multilang(LANG_INTERFACE_STATUS); %></div>
<div class="x_form_area">
<table id="WlInfoBindTable" class="x_table1">

<script>

if(wlan_module_enable){
	if(wlan_root_interface_up[0]){
		document.write('<tr><td class="x_td1"><% multilang(LANG_CHANNEL1); %></td><td class="x_td3">'+wlDefChannel[0]+'</td></tr>');
	}
	else
		document.write('<tr><td class="x_td1"><% multilang(LANG_CHANNEL1); %></td><td class="x_td2"></td></tr>');
}
else
	document.write('<tr><td class="x_td1"><% multilang(LANG_CHANNEL1); %></td><td class="x_td2"></td></tr>');

</script>
</table>
		<br>		
			<br>
			<table id="wl_settings" class="x_table1" border="1" cellpadding="1" cellspacing="1" width="100%">
			<tr class="tr" align="center" nowrap>
			<td width="10%" class="x_td1c"><% multilang(LANG_INTERFACE); %></td>
			<td width="20%" class="x_td1c"><% multilang(LANG_LINK_STATUS); %></td>
			<td width="20%" class="x_td1c"><% multilang(LANG_NAME); %></td>
			<td width="20%" class="x_td1c"><% multilang(LANG_ENCRYPTION); %><% multilang(LANG_STATE); %></td>
			</tr>
			</table>

			<br><br>
			<div class="x_sub_title"><% multilang(LANG_TX_RX_PKTS_STATUS); %></div> <br>
			<table id="lsteth" class="x_table1" border="1" cellpadding="1" cellspacing="1" width="100%">
			   <tr class="tr" align="center" nowrap>
					<td rowspan="2" class="x_td1c"><% multilang(LANG_INTERFACES); %></td>
					<td colspan="4" class="x_td1c"><% multilang(LANG_RX); %></td>
					<td colspan="4" class="x_td1c"><% multilang(LANG_TX); %></td>
				</tr>
			   <tr class="tr" align="center" nowrap>
					<td class="x_td1c"><% multilang(LANG_BYTES); %></td>
					<td class="x_td1c"><% multilang(LANG_PACKETS); %></td>
					<td class="x_td1c"><% multilang(LANG_ERROR); %></td>
					<td class="x_td1c"><% multilang(LANG_DROPS); %></td>
					<td class="x_td1c"><% multilang(LANG_BYTES); %></td>
					<td class="x_td1c"><% multilang(LANG_PACKETS); %></td>
					<td class="x_td1c"><% multilang(LANG_ERROR); %></td>
					<td class="x_td1c"><% multilang(LANG_DROPS); %></td>
				</tr>
			</table>

		<br><br>

			</div>
		</div>


<script type="text/javascript">WriteMainTitle("WLAN 5G<% multilang(LANG_INTERFACE_STATUS); %>", "wlan_info_5G");</script>
<div id="x_wlan_info_5G" class="x_main_content">

<div class="x_sub_title">WLAN 5G<% multilang(LANG_INTERFACE_STATUS); %></div>
<div class="x_form_area">
<table id="WlInfoBindTable5G" class="x_table1">

<script>

if(wlan_module_enable){
	if(wlan_root_interface_up[1]){
		document.write('<tr><td class="x_td1"><% multilang(LANG_CHANNEL1); %></td><td class="x_td3">'+wlDefChannel[1]+'</td></tr>');
	}
	else
		document.write('<tr><td class="x_td1"><% multilang(LANG_CHANNEL1); %></td><td class="x_td2"></td></tr>');
}
else
	document.write('<tr><td class="x_td1"><% multilang(LANG_CHANNEL1); %></td><td class="x_td2"></td></tr>');

</script>
</table>
		<br>		
			<br>
			<table id="wl_settings_5G" class="x_table1" border="1" cellpadding="1" cellspacing="1" width="100%">
			<tr class="tr" align="center" nowrap>
			<td width="10%" class="x_td1c"><% multilang(LANG_INTERFACE); %></td>
			<td width="20%" class="x_td1c"><% multilang(LANG_LINK_STATUS); %></td>
			<td width="20%" class="x_td1c"><% multilang(LANG_NAME); %></td>
			<td width="20%" class="x_td1c"><% multilang(LANG_ENCRYPTION); %><% multilang(LANG_STATE); %></td>
			</tr>
			</table>

			<br><br>
			<div class="x_sub_title"><% multilang(LANG_TX_RX_PKTS_STATUS); %></div> <br>
			<table id="lsteth_5G" class="x_table1" border="1" cellpadding="1" cellspacing="1" width="100%">
			   <tr class="tr" align="center" nowrap>
					<td rowspan="2" class="x_td1c"><% multilang(LANG_INTERFACE); %></td>
					<td colspan="4" class="x_td1c"><% multilang(LANG_RX); %></td>
					<td colspan="4" class="x_td1c"><% multilang(LANG_TX); %></td>
				</tr>
			   <tr class="tr" align="center" nowrap>
					<td class="x_td1c"><% multilang(LANG_BYTES); %></td>
					<td class="x_td1c"><% multilang(LANG_PACKETS); %></td>
					<td class="x_td1c"><% multilang(LANG_ERROR); %></td>
					<td class="x_td1c"><% multilang(LANG_DROPS); %></td>
					<td class="x_td1c"><% multilang(LANG_BYTES); %></td>
					<td class="x_td1c"><% multilang(LANG_PACKETS); %></td>
					<td class="x_td1c"><% multilang(LANG_ERROR); %></td>
					<td class="x_td1c"><% multilang(LANG_DROPS); %></td>
				</tr>
			</table>

		<br><br>

			</div>
		</div>


<script type="text/javascript">WriteMainTitle("LAN<% multilang(LANG_INTERFACE_STATUS); %>", "lan_info");</script>
<div id="x_lan_info" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_ONU_INFO); %></div>
<div class="x_form_area">
<table id="EthInfoBindTable" class="x_table1">
	<tbody><tr>
		<td class="x_td1" width="130" rowspan="2"><% multilang(LANG_IP_ADDRESS); %></td>
		<td class="x_td1">LAN<% multilang(LANG_IPV4_ADDRESS); %></td>
		<td class="x_td2"><span id="ethipaddr"></span></td>
	</tr>
	<tr>
		<td class="x_td1">LAN<% multilang(LANG_IPV6_ADDRESS2); %></td>
		<td class="x_td2"><span id="ipv6linkaddr"></span></td>
	</tr>
	<tr>
		<td class="x_td1"><% multilang(LANG_MAC_ADDRESS); %></td>
		<td class="x_td2" colspan="2"><span id="ethmacaddr"></span></td>
	</tr>
</tbody></table>
<br><br>
<div class="x_sub_title"><% multilang(LANG_TX_RX_PKTS_STATUS); %></div>
<br>
<table id="lsteth1" class="x_table1" border="1" cellpadding="1" cellspacing="1" width="100%">
			   <tr class="tr" align="center" nowrap>
					<td rowspan="2" class="x_td1"><% multilang(LANG_INTERFACE); %></td>
					<td colspan="4" class="x_td1"><% multilang(LANG_RX); %></td>
					<td colspan="4" class="x_td1"><% multilang(LANG_TX); %></td>
				</tr>
			   <tr class="tr" align="center" nowrap>
					<td class="x_td1"><% multilang(LANG_BYTES); %></td>
					<td class="x_td1"><% multilang(LANG_PACKETS); %></td>
					<td class="x_td1"><% multilang(LANG_ERROR); %></td>
					<td class="x_td1"><% multilang(LANG_DROPS); %></td>
					<td class="x_td1"><% multilang(LANG_BYTES); %></td>
					<td class="x_td1"><% multilang(LANG_PACKETS); %></td>
					<td class="x_td1"><% multilang(LANG_ERROR); %></td>
					<td class="x_td1"><% multilang(LANG_DROPS); %></td>
				</tr>
			</table>
			<br><br>
			<div class="x_sub_title"><% multilang(LANG_INTRANET_DEV_INFO); %></div>
			<br>
			<table id="lstlan" class="x_table1" border="1" cellpadding="1" cellspacing="1" width="100%">
			   <tr class="tr" align="center" nowrap>
					<td class="x_td1"><% multilang(LANG_IP_ADDRESS); %></td>
					<td class="x_td1"><% multilang(LANG_MAC_ADDRESS); %></td>
					<td class="x_td1"><% multilang(LANG_DEVICE_TYPE1); %></td>
				</tr>
			</table>
			<div class="x_sub_title"><% multilang(LANG_INTRANET_DEV_INFO); %><% multilang(LANG_STATISTICS); %></div>
			<table id="lstlan_stat" class="tablesorter table1 x_table1" border="1" cellpadding="1" cellspacing="1" width="100%">
				<thead>
				<tr class="tr" align="center" nowrap>
					<th class="x_td1"><% multilang(LANG_IP_ADDRESS); %></th>
					<th class="x_td1"><% multilang(LANG_MAC_ADDRESS); %></th>
					<th class="x_td1"><% multilang(LANG_RX_PKT); %></th>
					<th class="x_td1"><% multilang(LANG_RECIEVE_BYTES); %></th>
					<th class="x_td1"><% multilang(LANG_TX_PKT); %></th>
					<th class="x_td1"><% multilang(LANG_TRANSMIT_BYTES); %></th>
					<th class="x_td1">UDP session</th>
					<th class="x_td1">TCP session</th>
				</tr>
				</thead>
			<tbody>
			<% show_lan_staticis(); %>
			</tbody>
		</table>
<script type="text/javascript">WriteDynamicTable("", "LanInfoTableContainer");
FreshLaninfo();
</script> 
</div>

</div>

<script type="text/javascript">WriteMainTitle("DHCP<% multilang(LANG_INFORNMATION); %>", "dhcp_info");</script>
<div id="x_dhcp_info" class="x_main_content">
<div class="x_sub_title">DHCP<% multilang(LANG_INFORNMATION); %></div>
<div class="x_form_area">
<table id="lstdhcp" class="x_table1" border="1" cellpadding="1" cellspacing="1" width="100%">
			   <tr class="tr" align="center" nowrap>
			   		<td class="x_td1"><% multilang(LANG_PC_NAME); %></td>
					<td class="x_td1"><% multilang(LANG_MAC_ADDRESS); %></td>
					<td class="x_td1"><% multilang(LANG_IP_ADDRESS); %></td>
					<td class="x_td1"><% multilang(LANG_CONNECT_TIME); %></td>
					<td class="x_td1"><% multilang(LANG_REMAND_LEASE_TIME); %></td>
				</tr>
			</table>
<script type="text/javascript">WriteDynamicTable("", "DhcpInfoTableContainer");
FreshTable();
</script>
</div>

</div>
<script type="text/javascript">WriteMainTitle("USB<% multilang(LANG_INTERFACE); %>", "usb_state");</script>
<div id="x_usb_state" class="x_main_content">

<div class="x_sub_title">USB<% multilang(LANG_INTERFACE); %></div>
<div class="x_form_area">
<div align="left"><b>USB<% multilang(LANG_INTERFACE); %><% multilang(LANG_INFORNMATION); %></b><br><br>
			<table class="x_table1" border="1" cellpadding="0" cellspacing="1">
			<% getInfo("usbstate"); %>
			</table>
			</div>
		</div>
<script type="text/javascript">WriteDynamicTable("", "usb_stateTableContainer");
FreshUsbTable();
</script>
</div>

</div>


<div id="div_save" class="x_form_save">
	<input type="button" id="btn_save" class="btn_save" value="<% multilang(LANG_CONFIRM); %>" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>


