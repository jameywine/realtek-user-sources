<html>
<! Copyright (c) Realtek Semiconductor Corp., 2003. All Rights Reserved. ->
<head>
<meta http-equiv="Content-Type" content="text/html" charset="utf-8">
<script type="text/javascript" src="rollups/md5.js"></script>
<script type="text/javascript" src="php-crypt-md5.js"></script>
<SCRIPT language="javascript" src="/common.js"></SCRIPT>
<link rel="stylesheet" href="/admin/style.css">
<SCRIPT>
function setpass(obj)
{
 
 obj.isclick = 1;
 postTableEncrypt(document.cmlogin.postSecurityFlag, document.cmlogin);
}
function mlhandle()
{
 postTableEncrypt(document.formML.postSecurityFlag, document.formML);
 document.formML.submit();
}
</SCRIPT>
</head>
<body id="i_body">
<blockquote style="background-color: white; height:70%; margin-top: -10px">
<form action=/boaform/admin/formLoginMultilang method=POST name="formML">
<TABLE cellSpacing=0 cellPadding=0 width="100%" border=0>
  <TBODY>
  <TR vAlign=bottom>
    <TD width="200px">
    <A href=<% checkWrite("telecom_url"); %> ><IMG height=60 src="LoginFiles/logo.png" width=200 useMap=#n1E6.$Body.0.1E8 border=0 style="margin:10px" ></A>
    </TD>
	<!--<TD align=left width="170px"><div style="border-right: 0px solid #d9d9d9; color:#1a5384;">Residencial Modem</div></TD>-->
	<TD width="20px"></TD>
	<!--<TD align=left><div style="color:#1a5384;">V7921I1</div></TD>-->
	 <% checkWrite("loginSelinit"); %>
  </TR>
  </TBODY>
</TABLE>
<input type="hidden" name="postSecurityFlag" value="">
</form>
<div id="top_sep"></div>
<div id="backgr" ></div>
<CENTER>
<form action=/boaform/admin/formLogin method=POST name="cmlogin">
  <input type="hidden" name="challenge">
  <TABLE cellSpacing=0 cellPadding=0 border=0 id="login" style="border-top:2px solid #9fcbf2">
    <TBODY>
      <TR vAlign=top>
        <TD width=350><BR>		
          <TABLE cellSpacing=0 cellPadding=0 width="100%" border=0 >
            <TBODY>
              <TR vAlign=top>
				<TD vAlign=center width="10%"></TD>
                <TD align=left width="90%" colspan=5><FONT size=2><% multilang(LANG_LOGIN_PAGE_DESCRIPTION); %></FONT><BR><BR></TD>
			  </TR>
              <TR vAlign=center>
			    <TD vAlign=center width="10%"></TD>
				<td bgcolor="eeeeee" width="30px"><img src="LoginFiles/user.png" width=30 height=30 border=0></td>
                <TD vAlign=center width="20%" bgcolor="white"><DIV align=right><FONT color=#7f7f7f size=2><% multilang(LANG_USERNAME); %>:</FONT></DIV></TD>
                <TD vAlign=center width="5%" bgcolor="white"></TD>
                <TD vAlign=center width="50%" bgcolor="white"><FONT><INPUT maxLength=30 size=20 name=username value="TELMEX"></FONT></TD>
				<TD vAlign=center width="10%"></TD>
              </TR>
              <TR vAlign=center>
				<TD vAlign=center width="10%"></TD>
				<td bgcolor="eeeeee" width="30px"><img src="LoginFiles/key.png" width=30 height=30 border=0></td>
                <TD vAlign=center width="20%" bgcolor="white"><DIV align=right><FONT color=#7f7f7f size=2><% multilang(LANG_PASSWORD); %>:</FONT></DIV></TD>
                <TD vAlign=center width="5%" bgcolor="white"></TD>
                <TD vAlign=center width="50%" bgcolor="white"><FONT><INPUT type=password maxLength=30 size=20 name=password></FONT></TD>
				<TD vAlign=center width="10%"></TD>
              </TR>
			  <TR vAlign=top>
			  <TD colspan=6><BR></TD>
			  </TR>
              <TR vAlign=top>
                <TD align=center colspan=6 style="border-top:1px solid #eeeeee"><FONT size=2></FONT><INPUT type=submit value="<% multilang(LANG_LOGIN); %>" name=save onClick=setpass(this) style="margin-top: 9px; height:30px;width:200px; background-color:#65b8fb;"></TD>
              </TR>
            </TBODY>
   </TABLE>
        </TD>
      </TR>
    </TBODY>
  </TABLE>
  <input type="hidden" value="/admin/login.asp" name="submit-url">
  <input type="hidden" name="postSecurityFlag" value="">
</form>
</CENTER>
<DIV align=center></DIV>
</blockquote>
<div id='i_footer'>
  <input type='hidden' name='page_cookie_id' id='902346391'/>
  <iframe marginheight="0" marginwidth="0" border="0" scrolling="yes" noresize="noresize" name="foot" src="/admin/footer.asp" frameborder="0" width="100%" height="100%"></iframe>
</div>
<blockquote style="margin-top: -12px">
<font size="2" face="arial" color="gray"><center>
 Copyright 2017 All right reserved. Privacy Policy. </center></font>
</blockquote>
</BODY>
</HTML>
