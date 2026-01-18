
<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">

</style>

<script type="text/javascript">

<% initProductInfo(); %>

</script>

<script type="text/javascript">
var voiceName = "<% getInfo("voiceName"); %>";
//var ntpServerNum = "<% getInfo("ntp_server_num"); %>"; 
var ntpServerNum = 5;

function checkEmpty(field){
	if(field.value.length == 0){
		alert(field.name + " field can't be empty\n");
		field.value = field.defaultValue;
		field.focus();
		return false;
	}
	else
		return true;
}
function checkNumber(field){
    str =field.value ;
    for (var i=0; i<str.length; i++) {
    	if ( (str.charAt(i) >= '0' && str.charAt(i) <= '9'))
                        continue;
	field.value = field.defaultValue;
        alert("<% multilang(LANG_IT_SHOULD_BE_IN_NUMBER_0_9); %>");
        return false;
    }	
	return true;
}
function checkMonth(str) {
  d = parseInt(str, 10);
  if (d < 0 || d > 12)
      	return false;
  return true;
}
function checkDay(str, month) {
  d = parseInt(str, 10);
  m = parseInt (month, 10);
  if (m == 1 || m == 3 || m == 5 || m == 7 || m == 8 || m == 10 || m == 12) {
  	if (d < 0 || d > 31)
      		return false;
  }
  else if (m == 4 || m == 6 || m == 9 || m == 11) {
  	if (d < 0 || d > 31)
      		return false;
  }
  else if (m == 2) {
  	if (d < 0 || d > 29)
      		return false;
  }
  else
  	return false;
  return true;
}
function checkHour(str) {
  d = parseInt(str, 10);
  if (d < 0 || d >= 24)
      	return false;
  return true;
}
function checkTime(str) {
  d = parseInt(str, 10);
  if (d < 0 || d >= 60)
      	return false;
  return true;
}

function checkNTPtime(form){
	if((checkEmpty(form.year)& checkEmpty(form.month) & checkEmpty(form.hour)
	 & checkEmpty(form.day) &checkEmpty(form.minute) & checkEmpty(form.second))== false)
	 	return false;

	if((checkNumber(form.year)& checkNumber(form.month) & checkNumber(form.hour)
	 & checkNumber(form.day) &checkNumber(form.minute) & checkNumber(form.second))== false)
	 	return false;
	if(form.month.value == '0'){
		form.month.value = form.month.defaultValue;
        	alert("<% multilang(LANG_INVALID_MONTH_NUMBER_IT_SHOULD_BE_IN_NUMBER_1_9); %>");
		return false;
	}
	if (!checkMonth(form.month.value)) {
		alert("<% multilang(LANG_INVALID_MONTH_SETTING); %>");
		form.month.focus();
		return false;
	}
	if (!checkDay(form.day.value, form.month.value)) {
		alert("<% multilang(LANG_INVALID_DAY_SETTING); %>");
		form.day.focus();
		return false;
	}
	if (!checkHour(form.hour.value)) {
		alert("<% multilang(LANG_INVALID_HOUR_SETTING); %>");
		form.hour.focus();
		return false;
	}
	if (!checkTime(form.minute.value) || !checkTime(form.second.value)) {
		alert("<% multilang(LANG_INVALID_TIME_SETTING); %>");
		return false;
	}	
	return true;
}

function on_submit()
{
	var select1 = document.getElementById("ntpServerHost1");
	var srv1 = select1.options[select1.selectedIndex].text;
	var select2 = document.getElementById("ntpServerHost2");
	var srv2 = select2.options[select2.selectedIndex].text;
 	document.forms[0].if_type.value = document.forms[0].if_wan.selectedIndex;
	var select3, select4,select5, srv3, srv4,srv5;
	if (ntpServerNum>=3) {
		select3 = document.getElementById("ntpServerHost3");
		srv3 = select3.options[select3.selectedIndex].text;
	}
	if (ntpServerNum>=4) {
		select4 = document.getElementById("ntpServerHost4");
		srv4 = select4.options[select4.selectedIndex].text;	
	}
	if (ntpServerNum>=5) {
		select5 = document.getElementById("ntpServerHost5");
		srv5 = select5.options[select5.selectedIndex].text;	
	}

	with (document.forms[0]) {
		
		if (ntpEnabled.checked) {
			if (select1.value == "Other") {
				if (ntpServerOther1.value.length == 0) {	// == Other
					alert('<% multilang(LANG_ERROR_NTP_MANUAL_SETTING_BUT_VALUE_IS_EMPTY); %>');
					ntpServerOther1.focus();
					return;
				} else {
					server1.value = ntpServerOther1.value;
				}
			} else {
				server1.value = srv1;
			}
			console.log(select2.value);
			if (select2.value == "Other") {
			console.log("22222");
			console.log(ntpServerOther2.value.length);
				if (ntpServerOther2.value.length == 0) {	// == Other
					alert('<% multilang(LANG_ERROR_NTP_MANUAL_SETTING_BUT_VALUE_IS_EMPTY); %>');
					ntpServerOther2.focus();
					return;
				} else {
					server2.value = ntpServerOther2.value;
				}
			} else {
				if (ntpServerHost2.selectedIndex > 0)
					server2.value = srv2;
				else
					server2.value = "";
			}

			if (ntpServerNum>=3) {
				if (select3.value == "Other") {
					if (ntpServerOther3.value.length == 0) {	// == Other
						alert('<% multilang(LANG_ERROR_NTP_MANUAL_SETTING_BUT_VALUE_IS_EMPTY); %>');
						ntpServerOther3.focus();
						return;
					} else {
						server3.value = ntpServerOther3.value;
					}
				} else {
					if (ntpServerHost3.selectedIndex > 0)
						server3.value = srv3;
					else
						server3.value = "";
				}			
			}

			if (ntpServerNum>=4) {
				if (select4.value == "Other") {
					if (ntpServerOther4.value.length == 0) {	// == Other
						alert('<% multilang(LANG_ERROR_NTP_MANUAL_SETTING_BUT_VALUE_IS_EMPTY); %>');
						ntpServerOther4.focus();
						return;
					} else {
						server4.value = ntpServerOther4.value;
					}
				} else {
					if (ntpServerHost4.selectedIndex > 0)
						server4.value = srv4;
					else
						server4.value = "";
				}			
			}
			if (ntpServerNum>=5) {
				if (select5.value == "Other") {
					if (ntpServerOther5.value.length == 0) {	// == Other
						alert('<% multilang(LANG_ERROR_NTP_MANUAL_SETTING_BUT_VALUE_IS_EMPTY); %>');
						ntpServerOther5.focus();
						return;
					} else {
						server5.value = ntpServerOther5.value;
					}
				} else {
					if (ntpServerHost5.selectedIndex > 0)
						server5.value = srv5;
					else
						server5.value = "";
				}			
			}
			if ($("#interval").val() > 259200 || $("#interval").val() < 0) {
				alert("<% multilang(LANG_ERROR_NTP_SERVER_SYNC_INTERVAL_0_259200); %>");
				return;
			}
		}

		if (manual.checked)	
			checkNTPtime(XForm);
		$("#XForm").submit();
	}
}

</script>
<script type="text/javascript">
//<![CDATA[

Ont.CurMainMenu = "admin";
Ont.CurSubMenu  = "ntp";

var CurTime = {};

var ntpServers = new Array();
ntpServers[0] = 'time.nist.gov';
ntpServers[1] = '210.72.145.44';
ntpServers[0] = 'clock.fmt.he.net';
ntpServers[1] = 'clock.nyc.he.net';
ntpServers[2] = 'clock.sjc.he.net';
ntpServers[3] = 'clock.via.net';
ntpServers[4] = 'ntp1.tummy.com';
ntpServers[5] = 'time.cachenetworks.com';
ntpServers[6] = 'time.nist.gov';

var timeZones = new Array();
timeZones[0] = '(GMT-12:00) International Date Line West';
timeZones[1] = '(GMT-11:00) Midway Island, Samoa';
timeZones[2] = '(GMT-10:00) Hawaii';
timeZones[3] = '(GMT-09:00) Alaska';
timeZones[4] = '(GMT-08:00) Pacific Time, Tijuana';
timeZones[5] = '(GMT-07:00) Arizona, Mazatlan';
timeZones[6] = '(GMT-06:00) Central America';
timeZones[7] = '(GMT-05:00) Bogota, Lima, Quito';
timeZones[8] = '(GMT-04:00) Atlantic Time';
timeZones[9] = '(GMT-03:00) Newfoundland';
timeZones[10] = '(GMT-02:00) Mid-Atlantic';
timeZones[11] = '(GMT-01:00) Azores';
timeZones[12] = '(GMT-00:00) Casablanca, Monrovia';
timeZones[13] = '(GMT+01:00) Amsterdam, Berlin, Bern, Rome, Stockholm';
timeZones[14] = '(GMT+02:00) Athens, Istanbul, Minsk';
timeZones[15] = '(GMT+03:00) Baghdad';
timeZones[16] = '(GMT+04:00) Abu Dhabi, Muscat';
timeZones[17] = '(GMT+05:00) Ekaterinburg';
timeZones[18] = '(GMT+06:00) Almaty, Novosibirsk';
timeZones[19] = '(GMT+07:00) Bangkok, Hanoi, Jakarta';
timeZones[20] = '(GMT+08:00) Beijing, Chongqing, Hong Kong, Urumqi';
timeZones[21] = '(GMT+09:00) Osaka, Sapporo, Tokyo';
timeZones[22] = '(GMT+10:00) Brisbane';
timeZones[23] = '(GMT+11:00) Magadan';
timeZones[24] = '(GMT+12:00) Auckland, Wellington';

function WebInit()
{
	ntp_web_init();

	$("#manual").click(function() {
		//manualChange();
	});
	$("#ntpEnable").click(function() {
		//ntpEnableChange();
	});
	
	$("#ntpServerHost1").click(function() {
		ntpChange("ntpServerHost1", "ntpServerOther1");
	});
	
	$("#ntpServerHost2").click(function() {
		ntpChange("ntpServerHost2", "ntpServerOther2");
	});
	
	$("#ntpServerHost3").click(function() {
		ntpChange("ntpServerHost3", "ntpServerOther3");
	});
	
	$("#ntpServerHost4").click(function() {
		ntpChange("ntpServerHost4", "ntpServerOther4");
	});
	
	$("#ntpServerHost5").click(function() {
		ntpChange("ntpServerHost5", "ntpServerOther5");
	});
	
	$("#btn_save").click(function() {
		//ntp_web_submit();
		on_submit();
	});
	$("#btn_refresh").click(function() {
		window.location.reload();
	});
}


function getTimeZoneOffset(idx)
{
	var str = timeZones[idx];
	var ret = '';

	if (idx != 25 && idx != 26)
		ret = str.substr(4, 6);

	return ret;
}


function writeNtpList(needed)
{
	var reg = /ntpServerHost\d/;
	$.each($("select"), function(idx, obj) {
		if (reg.test(obj.id)) {
			if (obj.id != "ntpServerHost1") {
				$("<option></option>").val("None").text("None").appendTo(obj);
			}
			$.each(ntpServers, function(li, lv) {
				$("<option></option>").val(lv).text(lv).appendTo(obj);
			});
			$("<option></option>").val("Other").text("<% multilang(LANG_USER_DEFINED); %>").appendTo(obj);
		}
	});
}


function writeTimeZoneList()
{
	$.each(timeZones, function(li, lv) {
		$("<option></option>").val(getTimeZoneOffset(li)).text(lv).appendTo("#tmzone");
	});
}

function ntpChange(sltid, txtid)
{
	if ($("#" + sltid).val() == "Other") {
		$("#" + txtid).show();
	} else {
		$("#" + txtid).val("");
		$("#" + txtid).hide();
	}
}

function ntpEnableChange()
{
/*
	if ($("#ntpEnabled").prop("checked") == true) {
		$("#ntpConfig").show();
	} else {
		$("#ntpConfig").hide();
	}
	RecalcHelpHeight();
*/
	if (!document.forms[0].ntpEnabled.checked)	
		document.getElementById('ntpConfig').style.display = "none";
	else
		document.getElementById('ntpConfig').style.display = "block";
	RecalcHelpHeight();
	
}

function manualChange()
{
/*
	if ($("#manual").prop("checked") == true) {
		$("#manualconfig").show();
	} else {
		$("#manualconfig").hide();
	}
	RecalcHelpHeight();
*/
	if (!document.forms[0].manual.checked)	
		document.getElementById('manualconfig').style.display = "none";
	else
		document.getElementById('manualconfig').style.display = "block";
	RecalcHelpHeight();
}

function showtime()
{
	CurTime.second++;
	CurTime.num++;
	if (CurTime.second < 10)
	{
		CurTime.second = '0' + CurTime.second;
	}
	if (CurTime.second >= 60)
	{
		CurTime.minute++;
		CurTime.second = "00";
		if (CurTime.minute < 10)
		{
			CurTime.minute = '0' + CurTime.minute;
		}
	}		
	if (CurTime.minute >= 60)
	{
		CurTime.hour++;
		CurTime.minute = "00";
		if (CurTime.hour < 10)
		{
			CurTime.hour = '0' + CurTime.hour;
		}
		if (CurTime.hour > 12)
		{
			CurTime.hour = CurTime.hour - 12;
			CurTime.meridiem = "PM";
		}
		
		if (CurTime.meridiem == "PM" && CurTime.hour >= 11)
		{
			CurTime.hour = "00";
			CurTime.meridiem = "AM";
			CurTime.day++;
		}
	}

	if (CurTime.day > 28 && CurTime.monthup == 2)
	{
		CurTime.mon++;
		CurTime.day = 1;			
	}
	if (CurTime.day > 30 && CurTime.monthup == 3)
	{
		CurTime.mon++;
		CurTime.day = 1;			
	}
	if (CurTime.day > 31 && CurTime.monthup == 1)
	{
		CurTime.mon++;
		CurTime.day = 1;			
	}
	if (CurTime.mon > 12)
	{
		CurTime.mon = 1;
		CurTime.year++;
	}
	strCurrentTime = CurTime.mon + '/' + CurTime.day + '/' + CurTime.year + ' ' 
		+ CurTime.hour + ':' + CurTime.minute + ':' + CurTime.second + ' ' + CurTime.meridiem;
	if (CurTime.num > 20)
	{
		self.location.reload();
	}
	$("#curtime").val(strCurrentTime);
}

function ntp_web_init()
{
	var i = 0;

	writeNtpList();
	//writeTimeZoneList();
	with (document.forms[0]){
	<% init_sntp_page(); %>

	if (server1.value.length) {
		for (i = 0; i < ntpServers.length; i++) {
			if (server1.value == ntpServers[i]) {
				$("#ntpServerHost1").get(0).selectedIndex = i;
				break;
			}
		}
		if (i == ntpServers.length) {
			$("#ntpServerHost1").get(0).selectedIndex = i; // Set to 'Other'
			$("#ntpServerOther1").val(server1.value);
		}
	}
	ntpChange("ntpServerHost1", "ntpServerOther1");

	if (server2.value.length) {
		for (i = 0; i < ntpServers.length; i++) {
			if (server2.value == "None" ){
				$("#ntpServerHost2").get(0).selectedIndex = 0;
				break;
			}
			if (server2.value == ntpServers[i]) {
				$("#ntpServerHost2").get(0).selectedIndex = i+1;
				break;
			}
		}
		if (i == ntpServers.length) {
			$("#ntpServerHost2").get(0).selectedIndex = i+1; // Set to 'Other'
			$("#ntpServerOther2").val(server2.value);
		}
	}
	ntpChange("ntpServerHost2", "ntpServerOther2");

	if (server3.value.length) {
		for (i = 0; i < ntpServers.length; i++) {
			if (server3.value == "None" ){
				$("#ntpServerHost3").get(0).selectedIndex = 0;
				break;
			}
			if (server3.value == ntpServers[i]) {
				$("#ntpServerHost3").get(0).selectedIndex = i+1;
				break;
			}
		}
		if (i == ntpServers.length) {
			$("#ntpServerHost3").get(0).selectedIndex = i+1; // Set to 'Other'
			$("#ntpServerOther3").val(server3.value);
		}
	}
	ntpChange("ntpServerHost3", "ntpServerOther3");
	
	if (server4.value.length) {
		for (i = 0; i < ntpServers.length; i++) {
			if (server4.value == "None" ){
				$("#ntpServerHost4").get(0).selectedIndex = 0;
				break;
			}
			if (server4.value == ntpServers[i]) {
				$("#ntpServerHost4").get(0).selectedIndex = i+1;
				break;
			}
		}
		if (i == ntpServers.length) {
			$("#ntpServerHost4").get(0).selectedIndex = i+1; // Set to 'Other'
			$("#ntpServerOther4").val(server4.value);
		}
	}
	ntpChange("ntpServerHost4", "ntpServerOther4");
	
	if (server5.value.length) {
		for (i = 0; i < ntpServers.length; i++) {
			if (server5.value == "None" ){
				$("#ntpServerHost5").get(0).selectedIndex = 0;
				break;
			}
			if (server5.value == ntpServers[i]) {
				$("#ntpServerHost5").get(0).selectedIndex = i+1;
				break;
			}
		}
		if (i == ntpServers.length) {
			$("#ntpServerHost5").get(0).selectedIndex = i+1; // Set to 'Other'
			$("#ntpServerOther5").val(server5.value);
		}
	}
	ntpChange("ntpServerHost5", "ntpServerOther5");

	//$("#tmzone").get(0).selectedIndex = tmzone.selectedIndex;
	$("#ntpEnabled").checked = ntpEnabled.checked;
	$("#manual").checked = manual.checked;
	$("#if_wan").get(0).selectedIndex = if_wan.selectedIndex;
	$("#interval").val(interval.value);		
	//$("#curtime").val(NtpConfig.cur_time);
//voip wan init
//	var if_type_voip = document.forms[0].if_type.options[1];
//	if_type_voip.text = voiceName;
	ntpEnableChange();
	manualChange();
	//ParseTime();
	//setInterval("showtime();", 1000);
	}
}

function ntp_web_submit()
{
	if ($("#interval").val() > 259200 || $("#interval").val() < 0) {
		alert("<% multilang(LANG_ERROR_NTP_SERVER_SYNC_INTERVAL_0_259200); %>");
		return;
	}

	$("#XForm").submit();
}

//]]>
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
	//$("#XForm").attr("action", "/GponForm/" + Ont.CurSubMenu + "_Form");
	$("#XForm").attr("action", "/boaform/admin/" + "formTimezone");

	setTimeout(function(){window.top.location.hef = "logout.html";}, Ont.LogoutTimeout);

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
	var webdevicename=Ont.Webdevicename + " <% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %>";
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
		<div id="dev_info"><% multilang(LANG_TERM_MODEL); %>：<span id="device_name"></span></div>
		<div id="user_info"><% multilang(LANG_WELCOME); %>，<span id="login_username"></span>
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
<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />



<script type="text/javascript">WriteMainTitle("<% multilang(LANG_NTP_SERVER); %>", "time_server");</script>
<div id="x_time_server" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_NTP_SERVER_SETTING); %></div>
<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_CURRENT_TIME); %>：</li>
		<li class="x_form_input">
		<td><% getInfo("date"); %> </td>
		</li>
	</ul>

</div>

<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_MANUAL_SETTING); %></li>
		<li class="x_form_input"><input id="manual" name="manual" type="checkbox" onclick="return manualChange();"/></li>
	</ul>
<div id="manualconfig">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<div class="x_form_input" style="display:inline;">
			<input type="text" id="year" name="year" maxelength="4" size="4" value="<% getInfo("year"); %>"  />year
			<input type="text" id="month" name="month" maxelength="2" size="2" value="<% getInfo("month"); %>" />month
			<input type="text" id="day" name="day" maxelength="2" size="2" value="<% getInfo("day"); %>" />day
			<input type="text" id="hour" name="hour" maxelength="2" size="2" value="<% getInfo("hour"); %>" />hour
			<input type="text" id="minute" name="minute" maxelength="2" size="2" value="<% getInfo("minute"); %>" />min
			<input type="text" id="second" name="second" maxelength="2" size="2" value="<% getInfo("second"); %>" />sec
		</div>
	</ul>
</div>
</div>
<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NTP_SERVER_SYNC_INTERNET); %>：</li>
		<li class="x_form_input"><input id="ntpEnabled" name="ntpEnabled" type="checkbox" onclick="return ntpEnableChange();"/></li>
	</ul>

<div id="ntpConfig">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NTP_SERVER_1); %>：</li>
		<li class="x_form_input" style=" width: 380px;">
			<select id="ntpServerHost1" name='ntpServerHost1'>
			</select>&nbsp;&nbsp;
			<input type='text' id="ntpServerOther1" name='ntpServerOther1' />
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NTP_SERVER_2); %>：</li>
		<li class="x_form_input" style=" width: 380px;">
			<select id="ntpServerHost2" name='ntpServerHost2'>
			</select>&nbsp;&nbsp;
			<input type='text' id="ntpServerOther2"  name='ntpServerOther2' />
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NTP_SERVER_3); %>：</li>
		<li class="x_form_input" style=" width: 380px;">
			<select id="ntpServerHost3" name='ntpServerHost3'>
			</select>&nbsp;&nbsp;
			<input type='text' id="ntpServerOther3"  name='ntpServerOther3' />
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NTP_SERVER_4); %>：</li>
		<li class="x_form_input" style=" width: 380px;">
			<select id="ntpServerHost4" name='ntpServerHost4'>
			</select>&nbsp;&nbsp;
			<input type='text' id="ntpServerOther4"  name='ntpServerOther4' />
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NTP_SERVER_5); %>：</li>
		<li class="x_form_input" style=" width: 380px;">
			<select id="ntpServerHost5" name='ntpServerHost5'>
			</select>&nbsp;&nbsp;
			<input type='text' id="ntpServerOther5"  name='ntpServerOther5' />
		</li>
	</ul>
	<div style="display:none;">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NTP_SERVER_SYNC_WAN_TYPE); %>：</li>
		<li class="x_form_input">
			<select id="if_type" name="if_type">
				<option value = "0" selected>INTERNET</option>
				<option value = "1">VOIP</option>
				<option value = "2">TR069</option>
				<option value = "3">Other</option>
			</select>
		</li>
	</ul>
	</div>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NTP_SERVER_SYNC_WAN_LIST); %>：</li>
		<li class="x_form_input">
			  <select id="if_wan" name="if_wan">
			  <% if_wan_list("rt"); %>
			  </select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NTP_SERVER_SYNC_PERIOD); %>：</li>
		<li class="x_form_input"><input type='text' id="interval" name="interval" size="12" maxlength="6" value="86400" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" /><% multilang(LANG_ERROR_NTP_SERVER_SYNC_INTERVAL_0_259200); %></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_TIME_ZONE); %>：</li>
		<li class="x_form_input">
			<select id="tmzone" name="tmzone" style="width: 350px;">
			 <% timeZoneList(); %>
			</select>
		</li>
	</ul>
</div>
</div>

</div>

<div id="div_save" class="x_form_save">
	<input type='hidden' name="server1" id="server1" value="">
	<input type='hidden' name="server2" id="server2" value="">
	<input type='hidden' name="server3" id="server3" value="">
	<input type='hidden' name="server4" id="server4" value="">
	<input type='hidden' name="server5" id="server5" value="">
	<input type="hidden" name="submit-url" value="/ntp.asp">

	<input type="button" id="btn_refresh" class="btn_save" value="<% multilang(LANG_UPDATE); %>" />
	<input type="button" id="btn_save" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
</div>

</form>

<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>



