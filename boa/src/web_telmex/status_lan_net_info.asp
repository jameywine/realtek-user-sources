<% SendWebHeadStr();%>
<title>Device Status</title>
<script>
function removeClick(ip)
{
	document.forms[0].selectip.value = ip;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	document.forms[0].submit();
	
	return true;
}

function on_submit()
{
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
</SCRIPT>
</head>

<body>
<form action=/boaform/admin/formDeviceStatus method=POST name="device_status">
<div class="intro_main ">
	<p class="intro_title">Hanging Device Status</p>
	<p class="intro_content">This page shows hanging device status.</p>
</div>

<div class="column">
	<div class="column_title">
		<div class="column_title_left"></div>
			<p><% multilang(LANG_DEVICE); %><% multilang(LANG_STATUS_1); %></p>
		<div class="column_title_right"></div>
	</div>
	<div class="data_common">
		<table id="lstLanHost">
			<tr>
				<th colspan="2"><% multilang(LANG_DEVICE_COUNTER); %></th>
				<td colspan="8"> <% checkWrite("device_counter"); %></td>
			</tr>
			<tr class="hdb" align="center" nowrap>
				<td width = "15%"><font size=1px><b><% multilang(LANG_DEVICE_NAME); %></b></font></td>
				<td width = "5%"><font size=1px><b><% multilang(LANG_PORT); %></b></font></td>
				<td width = "15%"><font size=1px><b><% multilang(LANG_MAC_ADDRESS); %></b></font></td>
				<td width = "15%"><font size=1px><b><% multilang(LANG_IP_ADDRESS); %></b></font></td>
				<td width = "10%"><font size=1px><b><% multilang(LANG_CONNECT_TYPE); %></b></font></td>
				<td width = "10%"><font size=1px><b><% multilang(LANG_STATUS); %></b></font></td>
				<td width = "10%"><font size=1px><b><% multilang(LANG_UPTIME); %></b></font></td>
				<td width = "10%"><font size=1px><b><% multilang(LANG_LEASE_TYPE); %></b></font></td>
				<td width = "8%"><font size=1px><b><% multilang(LANG_EXPIRE_TIME); %></b></font></td>
				<td width = "2%"><font size=1px><b><% multilang(LANG_ACTION); %></b></font></td>
			</tr>
			<% lanNetInfoList(); %>
		</table>
	</div>
</div>

<div class="btn_ctl">
	<input type="hidden" value="/status_lan_net_info.asp" name="submit-url">
	<input type="hidden" name="selectip" value="">
	<input class="link_bg" type="submit" value="<% multilang(LANG_REFRESH); %>" onClick="return on_submit()">&nbsp;&nbsp;
	<input type="hidden" name="postSecurityFlag" value="">
</div> 
</form>
</body>
</html>

