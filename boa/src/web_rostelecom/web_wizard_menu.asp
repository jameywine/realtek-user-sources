<%SendWebHeadStr(); %>
<title>Html Wizard</title>

<body>
<form action=/boaform/form2WebWizardMenu method=POST name="WebWizardMenu">
    <div class="intro_main ">
       <p class="intro_title"><% multilang(LANG_SETUP_WIZARD); %></p>
       <p class="intro_content"><% multilang(LANG_SETUP_WIZARD_WILL_HELP_YOU_TO_CONFIGURE_BASIC_PARAMETERS_OF_YOUR_ROUTER); %></p>
    </div>
    <br>
    <div class="adsl clearfix">
       <input class="link_bg" type="submit" name="wizard" value="<% multilang(LANG_SETUP_WIZARD); %>"
        onclick="top.location.href='web_wizard_index.asp'">
       <input type="hidden" value="/web_wizard_index.asp" name="submit-url">
    </div>
    </form>
  </body>
</html>
