<% SendWebHeadStr();%>
<title>Remote Management<% multilang(LANG_CONFIGURATION); %></title>
<script language="javascript">
var nameflag = <% checkWrite("RMTACC"); %>
 
function on_init()
{
	<% checkWrite("httpenable"); %>
}

function applyCheck(obj)
{
	if (nameflag) {
		alert("HTTP remote access is forbidden to enable,please make sure all user passwords are not factory default");
		return false;
	}

	if(document.RmoteAccess.http_enable.checked)
	{
		if ( document.RmoteAccess.wanport.value.length == 0 ) {
			alert("No Wan Port");
			return false;
		}
		if ( document.RmoteAccess.session_time.value == "" ) {
			alert("No Session Time");
			return false;
		}
		if ( validateKey( document.RmoteAccess.session_time.value ) == 0 ) {
			alert("session timeout value should be 1-1440");
			return false;
		}
		if ( (document.RmoteAccess.session_time.value < 1) || (document.RmoteAccess.session_time.value > 1440) ) {
			alert("session timeout value should be 1-1440");
			return false;
		}
	}
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);

	return true;
}

</script>
</head>

<body onLoad="on_init();">
<div class="intro_main ">
	<p class="intro_title">Remote Management</p>
	<p class="intro_content"><!--<% multilang(LANG_THIS_PAGE_LET_USER_TO_CONFIG_SAMBA); %>--></p>
</div>
<form action=/boaform/admin/formRmoteAccess method=post name="RmoteAccess">

<div class="data_common data_common_notitle">
	<table>
		<tr>
			<th width=30%>Http Enable: </th>
			<td width=70%><input type="checkbox" name="http_enable" value="ON" </td>
		</tr>
		<tr>
			<th  width=30%>HTTP WAN Port:  </th>
			<td  width=70%><input type="text" name="wanport" size="10" maxlength="15"></td>
		</tr>

		<tr>
			<th width=30%>Session Timeout:</th>
			<td width=70%>
				<input type="text" name="session_time" size="10" maxlength="15">&nbsp;&nbsp;
				1~1440 Minutes
			</td>
		</tr>
	</table>
</div>
<div class="btn_ctl">
	<input class="link_bg" type="submit" value="Apply" name="apply" onClick="return applyCheck(this)">&nbsp; &nbsp; &nbsp; &nbsp;
	<input type="hidden" value="/remote_management.asp" name="submit-url"> 
	<input type="hidden" name="postSecurityFlag" value="">
</div>
</form>
<br><br>
</body>
</html>
