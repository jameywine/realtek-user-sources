<%SendWebHeadStr(); %>
<title><% multilang(LANG_PASSWORD); %><% multilang(LANG_WAN_CONFIGURATION); %></title>

<SCRIPT>
function checkPasswdFormat(passwd)
{
	/*
	   1. not less than 8 symbols
	   2. must contain at least one digit [0-9]
	   3. must contain at least one CAPITAL letter [A-Z]
	 */
	var testPWD =/^(?=.*[a-z])(?=.*[A-Z])(?=.*\d)[^]{8,30}$/;
	var result = testPWD.test(passwd);

	if(result)
		return 1;
	else
		return 0;
}

function saveChanges(obj)
{
   var password = document.password.newpass.value;

   if ( password != document.password.confpass.value) {
	alert('<% multilang(LANG_PASSWORD_IS_NOT_MATCHED_PLEASE_TYPE_THE_SAME_PASSWORD_BETWEEN_NEW_AND_CONFIRMED_BOX); %>');
	document.password.newpass.focus();
	return false;
  }

  if ( document.password.newpass.value.length == 0 ) {	
	alert('<% multilang(LANG_PASSWORD_CANNOT_BE_EMPTY_PLEASE_TRY_IT_AGAIN); %>');
	document.password.newpass.focus();
	return false;
  }

  if (includeSpace(password)) {
	alert('<% multilang(LANG_CANNOT_ACCEPT_SPACE_CHARACTER_IN_PASSWORD_PLEASE_TRY_IT_AGAIN); %>');
	document.password.newpass.focus();
	return false;
  }

  if (checkString(password) == 0 || checkPasswdFormat(password) == 0 ) {
	alert('<% multilang(LANG_PASSWORD_MUST_CONTAIN_AT_LEAST_1_BIG_LETTER_1_SMALL_LETTER_AND_1_DIGIT_AND_SHOULD_BE_NOT_LESS_THAN_8_SYMBOLS); %>');
	document.password.newpass.focus();
	return false;
  }
  obj.isclick = 1;
  postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
  return true;
}

</SCRIPT>
</head>

<BODY>
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_PASSWORD); %> <% multilang(LANG_WAN_CONFIGURATION); %></p>
	<p class="intro_content"> This page is used to set the account to access the web server of ADSL Router.
 Empty user name and password will disable the protection.</p>
</div>

<form action=/boaform/admin/formUserPasswordSetup method=POST name="password">
<div class="data_common data_common_notitle">
<table>
	<tr>
      <th><% multilang(LANG_LOGIN_USER); %>:</th>
      <td><% getInfo("login-user"); %></td>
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
<div class="btn_ctl">
	<input type="hidden" value="/admin/user-password.asp" name="submit-url">
	<input class="link_bg" type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>"  onClick="return saveChanges()">&nbsp;&nbsp;
	<input class="link_bg" type="reset" value="  <% multilang(LANG_RESET); %>  " name="reset">
	<input type="hidden" name="postSecurityFlag" value="">
</div>
</form>
</body>
</html>


