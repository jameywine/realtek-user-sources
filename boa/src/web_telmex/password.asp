<% SendWebHeadStr();%>
<meta HTTP-EQUIV='Pragma' CONTENT='no-cache'>
<title><% multilang(LANG_PASSWORD_CONFIGURATION); %></title>
<script type="text/javascript" src="base64_code.js"></script>
<SCRIPT>
function saveChanges(obj)
{
/*   if ( document.password.username.value.length == 0 ) {
	if ( !confirm('<% multilang(LANG_USER_ACCOUNT_IS_EMPTY_NDO_YOU_WANT_TO_DISABLE_THE_PASSWORD_PROTECTION); %>') ) {
		document.password.username.focus();
		return false;
  	}
	else
		return true;
  }*/

   if ( document.password.newpass.value != document.password.confpass.value) {
	alert("<% multilang(LANG_PASSWORD_IS_NOT_MATCHED_PLEASE_TYPE_THE_SAME_PASSWORD_BETWEEN_NEW_AND_CONFIRMED_BOX); %>");
	document.password.newpass.focus();
	return false;
  }

//  if ( document.password.username.value.length > 0 &&
//  		document.password.newpass.value.length == 0 ) {
  if (	document.password.oldpass.value.length == 0) {
	alert("<% multilang(LANG_PASSWORD_CANNOT_BE_EMPTY_PLEASE_TRY_IT_AGAIN); %>");
	document.password.oldpass.focus();
	return false;
  }
  
  if (	document.password.newpass.value.length == 0) {
	alert("<% multilang(LANG_PASSWORD_CANNOT_BE_EMPTY_PLEASE_TRY_IT_AGAIN); %>");
	document.password.newpass.focus();
	return false;
  }
/*  if ( includeSpace(document.password.username.value)) {
	alert("<% multilang(LANG_CANNOT_ACCEPT_SPACE_CHARACTER_IN_USER_NAME_PLEASE_TRY_IT_AGAIN); %>");
	document.password.username.focus();
	return false;
  }*/

  if (includeSpace(document.password.newpass.value)) {
	alert("<% multilang(LANG_CANNOT_ACCEPT_SPACE_CHARACTER_IN_PASSWORD_PLEASE_TRY_IT_AGAIN); %>");
	document.password.newpass.focus();
	return false;
  }
  if (checkString(document.password.newpass.value) == 0) {
	alert("<% multilang(LANG_INVALID_PASSWORD); %>");
	document.password.newpass.focus();
	return false;
  }
  if(checkStrongPassword(document.password.newpass.value)==0) {
  	alert('Password must consist of one number, one little letter, one capital letter and have ten characters at least. Please try it again.!');
	document.password.newpass.focus();
	return false;
  }
  
	document.password.encodeoldpass.value = encode64(document.password.oldpass.value);
	document.password.encodenewpass.value = encode64(document.password.newpass.value);
	document.password.encodeconfpass.value = encode64(document.password.confpass.value);

	disableTextField(document.password.oldpass);
	disableTextField(document.password.newpass);
	disableTextField(document.password.confpass);
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	
  return true;
}

</SCRIPT>
</head>

<BODY>
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_PASSWORD_CONFIGURATION); %></p>
	<p class="intro_content">  <% multilang(LANG_PAGE_DESC_SET_ACCOUNT_PASSWORD); %></p>
</div>
<form action=/boaform/formPasswordSetup method=POST name="password">
<div class="data_common data_common_notitle">
	<table>
		<tr>
			<th width="40%"><% multilang(LANG_USER); %><% multilang(LANG_NAME); %>:</th>
			<td><select size="1" name="userMode">
				<% checkWrite("userMode"); %>
				</select>
			</td>
		</tr>
		<tr>
			<th><% multilang(LANG_OLD_PASSWORD); %>:</th>
			<td><input type="password" name="oldpass" size="20" maxlength="30"></td>
		</tr>
		<tr>
			<th><% multilang(LANG_NEW_PASSWORD); %>:</th>
			<td><input type="password" name="newpass" size="20" maxlength="30"></td>
		</tr>
		<tr>
			<th><% multilang(LANG_CONFIRMED_PASSWORD); %>:</th>
			<td><input type="password" name="confpass" size="20" maxlength="30"></td>
		</tr>
	</table>
</div>
<div class="btn_ctl clearfix">
	<input type="hidden" value="/password.asp" name="submit-url">
	<input type="hidden" name="encodeoldpass" value="">
	<input type="hidden" name="encodenewpass" value="">
	<input type="hidden" name="encodeconfpass" value="">
	<input class="link_bg" type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="save" onClick="return saveChanges(this)">&nbsp;&nbsp;
	<input class="link_bg" type="reset" value="  <% multilang(LANG_RESET); %>  " name="reset">
	<input type="hidden" name="postSecurityFlag" value="">
</div>
</form>
<br><br>
</body>
</html>


