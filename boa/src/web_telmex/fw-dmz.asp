<%SendWebHeadStr(); %>
<title>DMZ <% multilang(LANG_CONFIGURATION); %></title>

<script>
function skip () { this.blur(); }
function saveClick(obj)
{
//  if (!document.formDMZ.enabled.checked)
  if (document.formDMZ.dmzcap[0].checked){
		obj.isclick = 1;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		return true;      
  	}
/*  if ( validateKey( document.formDMZ.ip.value ) == 0 ) {
	alert("Invalid IP address value. It should be the decimal number (0-9).");
	document.formDMZ.ip.focus();
	return false;
  }
  if( IsLoopBackIP( document.formDMZ.ip.value)==1 ) {
	alert("Invalid IP address value.");
	document.formDMZ.ip.focus();
	return false;
  }
  if ( !checkDigitRange(document.formDMZ.ip.value,1,0,223) ) {
      	alert('Invalid IP address range in 1st digit. It should be 0-223.');
	document.formDMZ.ip.focus();
	return false;
  }
  if ( !checkDigitRange(document.formDMZ.ip.value,2,0,255) ) {
      	alert('Invalid IP address range in 2nd digit. It should be 0-255.');
	document.formDMZ.ip.focus();
	return false;
  }
  if ( !checkDigitRange(document.formDMZ.ip.value,3,0,255) ) {
      	alert('Invalid IP address range in 3rd digit. It should be 0-255.');
	document.formDMZ.ip.focus();
	return false;
  }
  if ( !checkDigitRange(document.formDMZ.ip.value,4,1,254) ) {
      	alert('Invalid IP address range in 4th digit. It should be 1-254.');
	document.formDMZ.ip.focus();
	return false;
  }*/
	if (!checkHostIP(document.formDMZ.ip, 1))
		return false;

	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

function updateState()
{
//  if (document.formDMZ.enabled.checked) {
  if (document.formDMZ.dmzcap[1].checked) {
 	enableTextField(document.formDMZ.ip);
  }
  else {
 	disableTextField(document.formDMZ.ip);
	document.formDMZ.ip.value=""
  }
}

function LocalIp(DevHost)
{
	var Ip = DevHost.text.split('-');
	return Ip[Ip.length-1];
}

function hostChange()
{
	var hostIndex = document.formDMZ.hostlist.options[document.formDMZ.hostlist.selectedIndex].value;
	if((hostIndex>=0)&&(document.formDMZ.dmzcap[1].checked))
	{
		//document.formDMZ.ip.value = document.formDMZ.hostlist.options[document.formDMZ.hostlist.selectedIndex].text;
		document.formDMZ.ip.value = LocalIp(document.formDMZ.hostlist.options[document.formDMZ.hostlist.selectedIndex]);
	}
}
</script>
</head>

<body>
<div class="intro_main ">
	<p class="intro_title">DMZ <% multilang(LANG_CONFIGURATION); %></p>
	<p class="intro_content"><% multilang(LANG_A_DEMILITARIZED_ZONE_IS_USED_TO_PROVIDE_INTERNET_SERVICES_WITHOUT_SACRIFICING_UNAUTHORIZED_ACCESS_TO_ITS_LOCAL_PRIVATE_NETWORK_TYPICALLY_THE_DMZ_HOST_CONTAINS_DEVICES_ACCESSIBLE_TO_INTERNET_TRAFFIC_SUCH_AS_WEB_HTTP_SERVERS_FTP_SERVERS_SMTP_E_MAIL_SERVERS_AND_DNS_SERVERS); %></p>
</div>

<form action=/boaform/formDMZ method=POST name="formDMZ">
<div class="data_common data_common_notitle">
	<table>
	<tr><th width="30%"><% multilang(LANG_DMZ_HOST); %>:</th>
	      <td width="70%">
		<input type="radio" value="0" name="dmzcap" <% checkWrite("dmz-cap0"); %> onClick="updateState()"><% multilang(LANG_DISABLE); %>&nbsp;&nbsp;
		<input type="radio" value="1" name="dmzcap" <% checkWrite("dmz-cap1"); %> onClick="updateState()"><% multilang(LANG_ENABLE); %>&nbsp;&nbsp;
	      </td>
	</tr>
	<tr>
		<th><% multilang(LANG_DMZ_HOST); %> <% multilang(LANG_IP_ADDRESS); %>: </th>
		<td>
		<input type="text" name="ip" style="width:100px;position:absolute" size="15" maxlength="15" value="" >
		<span style="margin-left:60px;overflow:hidden;" >
			<select  name="hostlist"  style="width:120px;margin-left:-55px" onChange="hostChange()" >
				<option value="-1" >Lan Host List</option>
				<% showLanDevList(); %>
			</select>
		  </span>
		</td>
	</tr>
	</table>
</div>
<div class="btn_ctl">
	<input class="link_bg" type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="save" onClick="return saveClick(this)">
	<input class="link_bg" type="reset" value="<% multilang(LANG_RESET); %>" name="reset">
	<input type="hidden" value="/fw-dmz.asp" name="submit-url">
	<input type="hidden" name="postSecurityFlag" value="">
</div>
<div class="column">
	<div class="column_title">
		<div class="column_title_left"></div>
			<p><% multilang(LANG_DMZ); %> <% multilang(LANG_STATUS_1); %></p>
		<div class="column_title_right"></div>
	</div>
	<div class="data_common">
		<table id="DMZStatus">
			<tr class="hdb" align="center" nowrap>
				<td width = "30%"><font size=1px><b><% multilang(LANG_DEVICE_NAME); %></b></font></td>
				<td width = "30%"><font size=1px><b><% multilang(LANG_MAC_ADDRESS); %></b></font></td>
				<td width = "20%"><font size=1px><b><% multilang(LANG_IP_ADDRESS); %></b></font></td>
				<td width = "20%"><font size=1px><b><% multilang(LANG_DMZ); %> <% multilang(LANG_STATUS_1); %></b></font></td>
			</tr>
			<% DMZStatusList(); %>
		</table>
	</div>
</div>
<script> updateState(); </script>
</form>
<br><br>
</body>
</html>
