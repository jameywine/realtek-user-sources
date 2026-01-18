<%SendWebHeadStr(); %>
<title><% multilang(LANG_SYSTEM_LOG); %></title>

<script language="javascript">
var addr = '<% getInfo("syslog-server-ip"); %>';
var port = '<% getInfo("syslog-server-port"); %>';
var log_list = new Array();

function getLogPort() {
	var portNum = parseInt(port);
	if (isNaN(portNum) || portNum == 0)
		portNum = 514; // default system log server port is 514

	return portNum;
}

function hideInfo(hide) {
	var status = 'visible';

	if (hide == 1) {
		status = 'hidden';
		document.forms[0].logAddr.value = '';
		document.forms[0].logPort.value = '';
		changeBlockState('srvInfo', true);
	} else {
		changeBlockState('srvInfo', false);
		document.forms[0].logAddr.value = addr;
		document.forms[0].logPort.value = getLogPort();
	}
}

function hidesysInfo(hide) {
	var status = false;

	if (hide == 1) {
		status = true;
	}
	changeBlockState('sysgroup', status);
}

function changelogstatus() {
	with (document.forms[0]) {
		if (logcap[1].checked) {
			hidesysInfo(0);
			if (logMode.selectedIndex == 0) {
				hideInfo(1);
			} else {
				hideInfo(0);
			}
		} else {
			hidesysInfo(1);
			hideInfo(1);
		}
	}
}

function cbClick(obj) {
	var idx = obj.selectedIndex;
	var val = obj.options[idx].value;
	
	/* 1: Local, 2: Remote, 3: Both */
	if (val == 1)
		hideInfo(1);
	else
		hideInfo(0);
}

function check_enable()
{
	if (document.formSysLog.logcap[0].checked) {
		//disableTextField(document.formSysLog.msg);
		disableButton(document.formSysLog.refresh);		
	}
	else {
		//enableTextField(document.formSysLog.msg);
		enableButton(document.formSysLog.refresh);
	}
}               

/*function scrollElementToEnd (element) {
   if (typeof element.scrollTop != 'undefined' &&
       typeof element.scrollHeight != 'undefined') {
     element.scrollTop = element.scrollHeight;
   }
}*/

function clearClick()
{
	 document.formSysLog.apply.isclick = 0;
	 document.formSysLog.save_log.isclick = 0;
	 document.formSysLog.clear_log.isclick = 0;
}
function saveClick(obj)
{
	<% RemoteSyslog("check-ip"); %>
//	if (document.forms[0].logAddr.disabled == false && !checkIP(document.formSysLog.logAddr))
//		return false;
//	alert("Please commit and reboot this system for take effect the System log!");
	clearClick();
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

function on_submit(obj)
{
	clearClick();
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
function on_init()
{
	if(document.forms[0].logMode.options[document.forms[0].logMode.selectedIndex].value==1)
		hideInfo(1);
	else
		hideInfo(0);
	init_filter_option();
}

function filter_select()
{
	var filterSel = document.getElementById("filter_sel");
	var log_table = document.getElementById("log_table");
	var row;
	var cell;
	var sel_process = filterSel.options[filterSel.selectedIndex].value;
	if(log_table.rows)
	{
		while(log_table.rows.length > 1) 
			log_table.deleteRow(1);
	}
	for(var i = 0; i < log_list.length; i++)
	{
		var process_name = log_list[i].process.split("[");
		if(sel_process == "All" || sel_process == process_name[0])
		{
			row = log_table.insertRow(1);
			
			row.nowrap = true;
			row.vAlign = "top";

			cell = row.insertCell(0);
			cell.innerHTML = log_list[i].time;
			cell = row.insertCell(1);
			cell.innerHTML = log_list[i].facility;
			cell = row.insertCell(2);
			cell.innerHTML = log_list[i].level;
			cell = row.insertCell(3);
			cell.innerHTML = log_list[i].process;
			cell = row.insertCell(4);
			cell.innerHTML = log_list[i].msg;
		}
	}
}

function init_filter_option()
{
	var filterSel = document.getElementById("filter_sel");
	var processname;
	filterSel.options.add(new Option("All","All"));
	for(var i = 0; i < log_list.length; i++)
	{
		var j;
		processname = log_list[i].process.split("[");
		for(j =0; j < filterSel.length; j++)
		{
			if(filterSel.options[j].value == processname[0])
				break;
		}
		if(j == filterSel.length)
		{
			processname = log_list[i].process.split("[");
			filterSel.options.add(new Option(processname[0],processname[0]));
		}
	}
	filterSel.selectedIndex = 0;
	filter_select();
}
function showSaveClick(url)
{
	var wide=600;
	var high=400;
	if (document.all)
		var xMax = screen.width, yMax = screen.height;
	else if (document.layers)
		var xMax = window.outerWidth, yMax = window.outerHeight;
	else
	   var xMax = 640, yMax=480;
	var xOffset = (xMax - wide)/2;
	var yOffset = (yMax - high)/3;

	var settings = 'width='+wide+',height='+high+',screenX='+xOffset+',screenY='+yOffset+',top='+yOffset+',left='+xOffset+', resizable=yes, toolbar=no,location=no,directories=no,status=no,menubar=no,scrollbars=yes';

	window.open( url, 'syslog_save_format', settings );
}
</script>
</head>

<body onLoad="on_init();">
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_SYSTEM_LOG); %></p>
</div>

<form action=/boaform/formSysLog method=POST name=formSysLog>
<div class="data_common data_common_notitle">
	<table>
		<% ShowPPPSyslog("syslogppp"); %>		
		<TBODY id='sysgroup'>
			<tr>
				<th><% multilang(LANG_DISPLAY_LEVEL); %>:&nbsp;</th>
				<td ><select name='levelDisplay' size="1">
					<% checkWrite("syslog-display"); %>
				</select></td>
			</tr>
			<% RemoteSyslog("syslog-mode"); %>
			<tbody id='srvInfo'>
				<% RemoteSyslog("server-info"); %>
			</tbody>
		</TBODY>
	</table>
</div>

<div class="btn_ctl">
	<input class="link_bg" type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="apply" onClick="return saveClick(this)">
</div>

<div class="data_common data_common_notitle">
	<table>
		<tr>
			<th width=30%><% multilang(LANG_SAVE_LOG_TO_FILE); %>:</th>
			<td><input class="inner_btn" type="button" value="<% multilang(LANG_SAVE); %>..." name="save_log" onClick="showSaveClick('/syslog_save_format.asp')" class="link_bg"></td>
		</tr>
		<tr>
			<th><% multilang(LANG_CLEAR_LOG); %>:</th>
			<td><input class="inner_btn" type="submit" value="<% multilang(LANG_RESET); %>" name="clear_log" onClick="return on_submit(this)"></td>
		</tr>
	</table>
</div>


<div class="column">
	<div class="column_title">
		<div class="column_title_left"></div>
			<p><% multilang(LANG_SYSTEM_LOG); %></p>
			<p><select id="filter_sel" onChange="filter_select()"></select></p>
		<div class="column_title_right"></div>
	</div>
	<div class="data_common">
		<table id="log_table">
			<% sysLogList(); %>			
		</table>
	</div>
</div>

<div class="btn_ctl">
	<input class="link_bg" type="button" value="Refresh" name="refresh" onClick="javascript: window.location.reload()">
	<input type="hidden" value="/syslog_new.asp" name="submit-url">
	<input type="hidden" name="postSecurityFlag" value="">
</div>
<script>
	//check_enable();
	//scrollElementToEnd(this.formSysLog.msg);
</script>
</form>
<script>
	<% initPage("syslog"); %>
	<% initPage("pppSyslog"); %>
</script>
</blockquote>
</body>
</html>
