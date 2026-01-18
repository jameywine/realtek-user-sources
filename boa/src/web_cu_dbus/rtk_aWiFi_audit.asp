<html>
<! Copyright (c) Realtek Semiconductor Corp., 2003. All Rights Reserved. ->
<head>
<meta http-equiv="Content-Type" content="text/html" charset="utf-8">
<title><% multilang(LANG_AWIFI_AUDIT_CONFIGURATION); %></title>
<link rel="stylesheet" type="text/css" href="common_style.css" />
<script type="text/javascript" src="share.js">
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
<input type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="apply">&nbsp;&nbsp;
<input type="hidden" value="/rtk_aWiFi_audit.asp" name="submit-url"> 

</form>
</blockquote>
</body>
</html>


