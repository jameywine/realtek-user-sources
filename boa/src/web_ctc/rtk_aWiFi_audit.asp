<html>
<! Copyright (c) Realtek Semiconductor Corp., 2003. All Rights Reserved. ->
<head>
<meta http-equiv="Content-Type" content="text/html" charset="utf-8">
<title><% multilang(LANG_AWIFI_AUDIT_CONFIGURATION); %></title>
<script type="text/javascript" src="share.js"></script>
<script type="text/javascript" src="common.js">
</script>
<script language="javascript">

function changeAWiFiCap()
{
	with (document.formAWiFiAudit) {
		if (aWiFiAuditCap[0].checked) {
			/* Disable */
			//changeBlockState("conf", true);
			//ext_if = disabled;
		} else {
			/* Enable */
			//changeBlockState("conf", false);
			//ext_if = enabled;
		}
	}
}
function on_submit(obj){
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
</script>
</head>

<body onLoad="changeAWiFiCap();">
<blockquote>
<h2 class="page_title"><% multilang(LANG_AWIFI_AUDIT_CONFIGURATION); %></h2>

<table>
	<tr><td><font size=2>
	<% multilang(LANG_THIS_PAGE_LET_USER_TO_CONFIG_AWIFIAUDIT); %>
	</font></td></tr>
	<tr><td><hr size=1 noshade align=top></td></tr>
</table>

<form action=/boaform/rtk_formAWiFiAudit method=post name="formAWiFiAudit">
<table>
	<tr>
	<th><% multilang(LANG_AWIFI_AUDIT); %>&nbsp;:</th>
	<td>
		<input type="radio" value="0" name="aWiFiAuditCap" <% checkWrite("rtk_aWiFi-audit-cap0"); %>><% multilang(LANG_AUDIT_TYPE); %>&nbsp;&nbsp;
		<input type="radio" value="1" name="aWiFiAuditCap" <% checkWrite("rtk_aWiFi-audit-cap1"); %>><% multilang(LANG_QZT_TYPE); %>
	</td>
	</tr>	
</table>

<br>
<input type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="apply" onClick="return on_submit(this)">&nbsp;&nbsp;
<input type="hidden" value="/rtk_aWiFi_audit.asp" name="submit-url"> 
<input type="hidden" name="postSecurityFlag" value="">
</form>
</blockquote>
</body>
</html>


