<% SendWebHeadStr();%>
<title><% multilang(LANG_GPON_SETTINGS); %></title>
<script type="text/javascript" src="base64_code.js"></script>
<script>
var pw_length = <% fmgpon_checkWrite("ploam_pw_length"); %>;
var loidPassword = "<% fmgpon_checkWrite("fmgpon_loid_password"); %>";
var ploamPassword = "<% fmgpon_checkWrite("fmgpon_ploam_password"); %>";

function applyclick(obj)
{
	/* LOID */
	if (document.formgponconf.fmgpon_loid.value=="") {		
		alert('<% multilang(LANG_LOID_CANNOT_BE_EMPTY); %>');
		document.formgponconf.fmgpon_loid.focus();
		return false;
	}
	/* LOID Password */
	if (document.formgponconf.fmgpon_loid_password.value=="") {		
		alert('<% multilang(LANG_LOID_PASSWORD_CANNOT_BE_EMPTY); %>');
		document.formgponconf.fmgpon_loid_password.focus();
		return false;
	}
	if (includeSpace(document.formgponconf.fmgpon_loid_password.value)) {		
		alert('<% multilang(LANG_CANNOT_ACCEPT_SPACE_CHARACTER_IN_LOID_PASSWORD); %>');
		document.formgponconf.fmgpon_loid_password.focus();
		return false;
	}
	if (checkString(document.formgponconf.fmgpon_loid_password.value) == 0) {		
		alert('<% multilang(LANG_INVALID_LOID_PASSWORD); %>');
		document.formgponconf.fmgpon_loid_password.focus();
		return false;
	}
	document.formgponconf.encodefmgpon_loid_password.value =encode64(document.formgponconf.fmgpon_loid_password.value);
	
	/* PLOAM Password */
	if (document.formgponconf.fmgpon_ploam_password.value=="") {		
		alert('<% multilang(LANG_PLOAM_PASSWORD_CANNOT_BE_EMPTY); %>');
		document.formgponconf.fmgpon_ploam_password.focus();
		return false;
	}
	if (includeSpace(document.formgponconf.fmgpon_ploam_password.value)) {		
		alert('<% multilang(LANG_CANNOT_ACCEPT_SPACE_CHARACTER_IN_PLOAM_PASSWORD); %>');
		document.formgponconf.fmgpon_ploam_password.focus();
		return false;
	}
	if (checkString(document.formgponconf.fmgpon_ploam_password.value) == 0) {		
		alert('<% multilang(LANG_INVALID_PLOAM_PASSWORD); %>');
		document.formgponconf.fmgpon_ploam_password.focus();
		return false;
	}
	if( document.formgponconf.fmgpon_ploam_password.value.length>pw_length )
	{		
		alert('<% multilang(LANG_PLOAM_PASSWORD_SHOULD_BE_10_CHARACTERS); %>');
		document.formgponconf.fmgpon_ploam_password.focus();
		return false;
	}
	document.formgponconf.encodefmgpon_ploam_password.value=encode64(document.formgponconf.fmgpon_ploam_password.value);
	disableTextField(document.formgponconf.fmgpon_loid_password);
	disableTextField(document.formgponconf.fmgpon_ploam_password);
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
function on_init()
{
	document.formgponconf.fmgpon_loid_password.value =decode64(loidPassword);
	document.formgponconf.fmgpon_ploam_password.value =decode64(ploamPassword);
}
</script>
</head>

<body onLoad="on_init();">
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_GPON_SETTINGS); %></p>
	<p class="intro_content"><% multilang(LANG_THIS_PAGE_IS_USED_TO_CONFIGURE_THE_PARAMETERS_FOR_YOUR_GPON_NETWORK_ACCESS); %></p>
</div>
<form action=/boaform/admin/formgponConf method=POST name="formgponconf">
<div class="data_common data_common_notitle">
	<table>
		<tr>
			<th width="40%"><% multilang(LANG_LOID); %>:</th>
			<td><input type="text" name="fmgpon_loid" size="20" maxlength="20" value="<% fmgpon_checkWrite("fmgpon_loid"); %>"></td>
		</tr>
		<tr>
			<th width="40%"><% multilang(LANG_LOID_PASSWORD); %>:</th>
			<td><input type="text" name="fmgpon_loid_password" size="20" maxlength="12" value =""></td>
		</tr>
		<tr>
			<th width="40%"><% multilang(LANG_PLOAM_PASSWORD); %>:</th>
			<td><input type="text" name="fmgpon_ploam_password" size="36" maxlength="36" value ="" ></td>
		</tr>
		<tr>
			<th><% multilang(LANG_SERIAL_NUMBER); %>:</th>
			<td><% fmgpon_checkWrite("fmgpon_sn"); %></td>
		</tr>
		<tr>
			<th width="40%"><% multilang(LANG_DEVICE_TYPE); %>:</th>
			<th><select size="1" name="DeviceType" >
			<% fmgpon_checkWrite("DeviceType"); %>
			</select>
			</th>
		</tr>
		<% showOMCI_OLT_mode(); %>
	</table>
</div>
<div class="btn_ctl clearfix">
	<input type="hidden" name="encodefmgpon_loid_password" value="">
	<input type="hidden" name="encodefmgpon_ploam_password" value="">
      <input class="link_bg" type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="apply" onClick="return applyclick(this)">&nbsp;&nbsp;
      <input type="hidden" value="/gpon.asp" name="submit-url">
      <input type="hidden" name="postSecurityFlag" value="">
</div>
</form>
<br><br>
</body>
</html>
