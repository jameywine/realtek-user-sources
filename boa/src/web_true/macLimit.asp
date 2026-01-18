<% SendWebHeadStr();%>
<title><% multilang(LANG_MAC_LIMIT); %></title>
<script>
function on_submit()
{
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
</script>
</head>

<body>
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_MAC_LIMIT); %></p>
	<p class="intro_content">This page be used to config MAC limit.</p>
</div>

<form action=/boaform/admin/formMACLimit method=POST name="formMACLimit">
<div class="data_common data_common_notitle">
<table border=0 width="500" cellspacing=4 cellpadding=0>		
		<tr>
			<th><% multilang(LANG_MAC_LIMIT); %>(0 means not setting):</th>
			 <td><input type="text" name="txt_wanlimit" size="12" maxlength="12" value=<% getInfo("wan_limit"); %>></td>
			</td>
		</tr>
	</table>
</div>
<div class="btn_ctl">
	<input class="link_bg" type="submit" class="button" value="<% multilang(LANG_APPLY_CHANGES); %>" onClick="return on_submit()">
	<input type="hidden" value="/admin/macLimit.asp" name="submit-url">
	<input type="hidden" name="postSecurityFlag" value="">		
</div>
</form>
</body>
</html>

