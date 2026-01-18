
function voip_web_submit()
{
	// TODO: validate user input parameters when do submit
	var type;
	
	if(voipGlobalCfg.VoipType == "sip")
	{
		type = 1;
	}
	else
	{
		type = 0;
	}
	
	if(type != $("#voip_type").val())
	{
		var result = confirm('是否要切换语音模式？');
	
		if(0 == result)
		{
			return;
		}
	}
	else
	{
		if(false==doCheck(voipGlobalCfg.VoipType))
			return;
		$("#proxy0_addr").val($("#proxy0_addr").val().replace(/\s+/g,""));
		$("#proxy0_obAddr").val($("#proxy0_obAddr").val().replace(/\s+/g,""));
		$("#reg_proxy0_addr").val($("#reg_proxy0_addr").val().replace(/\s+/g,""));
		$("#proxy1_addr").val($("#proxy1_addr").val().replace(/\s+/g,""));
		$("#proxy1_obAddr").val($("#proxy1_obAddr").val().replace(/\s+/g,""));
		$("#reg_proxy1_addr").val($("#reg_proxy1_addr").val().replace(/\s+/g,""));
	}
	$("#XForm").submit();
}

function proxyEnableChange()
{
	if ($("#en_proxy").prop("checked") == true) {
		$("#proxy0_addr").attr("disabled", false);
		$("#proxy0_port").attr("disabled", false);
	} else {
		$("#proxy0_addr").val("");
		$("#proxy0_addr").attr("disabled", true);
		$("#proxy0_port").attr("disabled", true);

	}
}

function obProxyEnChan()
{
	if ($("#en_ob_proxy").prop("checked") == true){
		$("#proxy0_obAddr").attr("disabled", false);
		$("#proxy0_obPort").attr("disabled", false);
	} else {
		$("#proxy0_obAddr").val("");
		$("#proxy0_obAddr").attr("disabled", true);
		$("#proxy0_obPort").attr("disabled", true);

	}
}

function registerEnChan()
{
	if ($("#en_register").prop("checked") == true){
		$("#reg_proxy0_addr").attr("disabled", false);
		$("#reg_proxy0_port").attr("disabled", false);
	} else {
		$("#reg_proxy0_addr").val("");
		$("#reg_proxy0_addr").attr("disabled", true);
		$("#reg_proxy0_port").attr("disabled", true);
	}
}
function secproxyEnChan()
{
	if ($("#en_sec_proxy").prop("checked") == true){
		$("#proxy1_addr").attr("disabled", false);
		$("#proxy1_port").attr("disabled", false);
	} else {
		$("#proxy1_addr").val("");
		$("#proxy1_addr").attr("disabled", true);
		$("#proxy1_port").attr("disabled", true);
	}
}
function secoutproxyEnChan()
{
	if ($("#en_sec_out_proxy").prop("checked") == true) {
		$("#proxy1_obAddr").attr("disabled", false);
		$("#proxy1_obPort").attr("disabled", false);
	} else {
		$("#proxy1_obAddr").val("");
		$("#proxy1_obAddr").attr("disabled", true);
		$("#proxy1_obPort").attr("disabled", true);
	}
}

function secregisterEnChan()
{
	if ($("#en_sec_register").prop("checked") == true) {
		$("#reg_proxy1_addr").attr("disabled", false);
		$("#reg_proxy1_port").attr("disabled", false);
	} else {
		$("#reg_proxy1_addr").val("");
		$("#reg_proxy1_addr").attr("disabled", true);
		$("#reg_proxy1_port").attr("disabled", true);
	}
}
function heartBeatEnChan()
{
	if ($("#sip_en_heartbeat").prop("checked") == true){
		$("#HeartbeatCycle").attr("disabled", false);
	} else {
		$("#HeartbeatCycle").attr("disabled", true);
	}
	$("#HeartbeatCycle").val(sipCfg.heartBeatCycle);
}
function sessionEnableEnChan()
{
	if ($("#sessionEnable").prop("checked") == true){
		$("#proxy0_sessionExpiry").attr("disabled", false);
	} else {
		$("#proxy0_sessionExpiry").attr("disabled", true);
	}
	$("#proxy0_sessionExpiry").val(sipCfg.sessionExpiry);
}
function dialplanEnChan()
{
	if ($("#digitmap_enable").prop("checked") == true){
		$("#dialplan").show();
	} else {
		$("#dialplan").hide();
	}
}

function specialdialplanEnChan()
{
	if ($("#digitmap_special_enable").prop("checked") == true){
		$("#digitmap_special").show();
	} else {
		$("#digitmap_special").hide();
	}
}

function PBXPrefixEnChan()
{
	if ($("#PBXPrefixEnable").prop("checked") == true){
		$("#PBXPrefix").attr("disabled", false);
	} else {
		$("#PBXPrefix").attr("disabled", true);
	}
	$("#PBXPrefix").val(sipCfg.PBXPrefix);
}
$("#dialplan").val()

function ValidateDialplan(str)
{
	var len = str.length;
	var ValidString = "0123456789-()[]{}.*#Xx.T|ABCDEFtSL";

	for (var i = 0; i < len; i++)
	{
		var ch = str.charAt(i);
		if (-1 == ValidString.indexOf(ch))
		{
			alert("拨号规则中有非法字符，请输入有效的拨号规则！");
			return false;
		}
	}

	if (len > 4096)
	{
		alert("SIP拨号规则长度不能超过4096字节！");
		return false;
	}

	return true;
}

function  numCheck(str)
{
	
	var validstr="+0123456789*#_-@.:";
	var len = str.length;
	
	
	for (var i = 0; i < len; i++)
	{
		var ch = str.charAt(i);
		if(!((ch>="a"&&ch<="z")||(ch>="A"&&ch<="Z")))
		{
			if(-1==validstr.indexOf(ch))
				return false;
		}
	}
	return true;
}

function PbxPrefixCheck(str)
{
	var len = str.length;
	if(len > 20)
	{
		return false;
	}
	return true;
}

function  doCheck(voip_type)
{
	if (voip_type == "sip")
	{
		// proxy0_port, proxy0_obPort
		var spp = parseInt($("#proxy0_port").val());
		var sop = parseInt($("#proxy0_obPort").val());
		var srp = parseInt($("#reg_proxy0_port").val());
		var spp_sec = parseInt($("#proxy1_port").val());
		var sop_sec = parseInt($("#proxy1_obPort").val());
		var srp_sec = parseInt($("#reg_proxy1_port").val());
		var phonenum1 = $("#port1_number").val();
		if ($("#en_proxy").prop("checked") == true)
		{
			if (spp < 0 || spp > 65535)
			{
				alert("主SIP代理端口号有效范围为：0~65535！");
				return false;
			}
		}
		if ($("#en_ob_proxy").prop("checked") == true)
		{
			if (sop < 0 || sop > 65535)
			{
				alert("主Outbound服务器端口号有效范围为：0~65535！");
				return false;
			}
		}
		if ($("#en_register").prop("checked") == true)
		{
			if (srp < 0 || srp > 65535)
			{
				alert("主sip注册端口号有效范围为：0~65535！");
				return false;
			}
		}
		if ($("#en_sec_proxy").prop("checked") == true)
		{
			if (spp_sec < 0 || spp_sec > 65535)
			{
				alert("备用SIP代理端口号有效范围为：0~65535！");
				return false;
			}
		}
		if ($("#en_sec_out_proxy").prop("checked") == true)
		{
			if (sop_sec < 0 || sop_sec > 65535)
			{
			alert("备用Outbound服务器端口号有效范围为：0~65535！");
			return false;
			}
		}
		if ($("#en_sec_register").prop("checked") == true)
		{
			if (srp_sec < 0 || srp_sec > 65535)
			{
			alert("备用sip注册端口号有效范围为：0~65535！");
			return false;
			}
		}
		if((parseInt($("#flash_hook_time_min").val()) != 0) && (parseInt($("#flash_hook_time_min").val()) <10 ||parseInt($("#flash_hook_time_min").val())>300))
		{
			alert("拍叉最小时间范围10~300");
			return false;
		}
		if((parseInt($("#flash_hook_time").val()) != 0) && (parseInt($("#flash_hook_time").val()) <200 ||parseInt($("#flash_hook_time").val())>1000))
		{
			alert("拍叉最大时间范围200~1000");
			return false;
		}
		if((parseInt($("#off_hook_alarm").val()) != 0) && (parseInt($("#off_hook_alarm").val()) <10 ||parseInt($("#off_hook_alarm").val())>20))
		{
			alert("摘机不拨号的时间10~20");
			return false;
		}
		if(parseInt($("#auto_dial").val()) <0 ||parseInt($("#auto_dial").val())>360)
		{
			alert("位间短定时器时间1~360");
			return false;
		}
		if(parseInt($("#InterDigitTimerLong").val()) <0 ||parseInt($("#InterDigitTimerLong").val())>360)
		{
			alert("位间长定时器时间1~360");
			return false;
		}
		if (ValidateDialplan($("#dialplan").val()) == false)
		{
			return false;
		}
		if (ValidateDialplan($("#digitmap_special").val()) == false)
		{
			return false;
		}
		if (PbxPrefixCheck($("#PBXPrefix").val()) == false)
		{
			return false;
		}
		if(numCheck(phonenum1)== false)
		{
			alert("用户号码格式错误，请输入有效的用户号码！");
			$("#port1_number").focus();
			return false;
		}		
		if(false==hotlineCheck())
		{
			return false;
		}
		if(voipGlobalCfg.MaxLineNum == 2)
		{
			var phonenum2 = $("#port2_number").val();
			if (numCheck(phonenum2)== false)
			{
				alert("用户号码格式错误，请输入有效的用户号码！");
				$("#port2_number").focus();
				return false;
			}
		}		
	}

	for (i = 0; i < voipGlobalCfg.MaxLineNum; i++)
	{
		/*
		for (j = 0; j < 3; j++)
		{
			var pname = "#voip_codec" + (j+1) + "_prio" + (i+1);
			if (parseInt($(pname).val()) < 1)
			{
				alert("编解码的优先级必须大于0!");
				$(pname).focus();
				return false;
			}

			for (k = j+1; k < 4; k++)
			{
				var kname = "#voip_codec" + (k+1) + "_prio" + (i+1);

				if (parseInt($(kname).val()) < 1)
				{
					alert("编解码的优先级必须大于0!");
					$(kname).focus();
					return false;
				}

				if ($(pname).val() == $(kname).val())
				{
					alert("同一POTS口不同编解码的优先级不能配置为相同的值!");
					$(kname).focus();
					return false;
				}
			}
		}
		*/
	}
	
	for (j = 0; j < 3; j++)
	{
		var pname = "#preced" + (j+1);

		for (k = j+1; k < 4; k++)
		{
			var kname = "#preced" + (k+1);

			if ($(pname).val() == $(kname).val())
			{
				alert("同一POTS口不同编解码的优先级不能配置为相同的值!");
				$(kname).focus();
				return false;
			}
		}
	}

	return true;
}
function WriteWanList()
{
	var table = "";
	table += '<select id="voip_wan" name="voip_wan" disabled="disabled">\n';    
	if (wanNum == 0)
	{
		table += '<option value="0">没有VOIP WAN连接</option>\n';
		table += '</select>\n';
		$("#div_voip_wan").html(table);
		return;
	}

	for (var i = 0; i < wanNum; i++)
	{
		table += '<option value="' + wan_list[i].index + '">' + wan_list[i].name + '</option>\n';
	}
	table += '</select>\n';
	$("#div_voip_wan").html(table);
	$("#voip_wan").selectedIndex = 0;
}

function hotlineCheck()
{
	/*
	var i = 1 ;
	
	for(i ; i <= parseInt(voipGlobalCfg.MaxLineNum); i++ )
	{	
		if($("#sip_hotline_pots" + i).prop("checked") == true)
		{
			if(($("#sip_hotline_type_pots" + i + "_im").prop("checked") == false) 
				&& ($("#sip_hotline_type_pots" + i + "_delay").prop("checked") == false))
			{
				alert("请选择帐户"+i+"的热线类型");
				return false;
			}
		}
	}
	*/
}

function voip_Cfg_By_Init()
{
	$("#voip_cfg_by_omci").hide();
	$("#voip_cfg_info").hide();
	$("#voip_cfg_by_tr069").show();
	$("#voip_basiccfg").show();
	$("#voip_advcfg").show();	
	$("#show_voip_cfg_by_omci").hide();
}

function voip_User_Hide()
{	
	$("#div_voip_sip").hide();
	if(voipGlobalCfg.MaxLineNum == 1)
	{	
		$("#sip_name2").hide();
		$("#enable_pots2").hide();
		$("#num_pots2").hide();
		$("#user_pots2").hide();
		$("#pass_pots2").hide();
		$("#name2").hide();
		$("#en_callid2").hide();	
		$("#call_waiting2").hide();		
		$("#call_3way2").hide();		
		$("#hot_line_option2").hide();
		$("#hotline2").hide();	
		$("#hotline_delay2").hide();
		$("#exit2").hide();
		$("#enter2").hide();
	}
}

function voip_Cfg_SIP_Init()
{
		WriteWanList();
		$("#voip_type").val(sipCfg.voip_type);
		$("#div_voip_sip").show();
		$("#proxy0_domain_name").val(sipCfg.localDomain);
		$("#proxy1_domain_name").val(sipCfg.localDomainSec);
		$("#sip_trans_port").val(sipCfg.transPort);
		$("#en_proxy").prop("checked", (sipCfg.proxyAddr == "")?false:true);
		$("#proxy0_addr").val(sipCfg.proxyAddr);
		$("#proxy0_port").val(sipCfg.proxyPort);
		$("#en_ob_proxy").prop("checked", (sipCfg.obProxyAddr == "")?false:true);
		$("#proxy0_obAddr").val(sipCfg.obProxyAddr);
		$("#proxy0_obPort").val(sipCfg.obPorxyPort);
		$("#en_register").prop("checked", (sipCfg.regAddr == "")?false:true);
		$("#reg_proxy0_addr").val(sipCfg.regAddr);
		$("#reg_proxy0_port").val(sipCfg.regPort);
		$("#en_sec_proxy").prop("checked", (sipCfg.proxyAddrSec == "")?false:true);
		$("#proxy1_addr").val(sipCfg.proxyAddrSec);
		$("#proxy1_port").val(sipCfg.proxyPortSec);
		$("#en_sec_out_proxy").prop("checked", (sipCfg.obProxySec  == "")?false:true);
		$("#proxy1_obAddr").val(sipCfg.obProxySec );
		$("#proxy1_obPort").val(sipCfg.obProxyPortSec);
		$("#en_sec_register").prop("checked", (sipCfg.regAddrSec == "")?false:true);
		$("#reg_proxy1_addr").val(sipCfg.regAddrSec);
		$("#reg_proxy1_port").val(sipCfg.regPortSec);
		$("#dialplan").val(sipCfg.dialPlan);
		$("#sip_en_heartbeat").prop("checked", (sipCfg.heartBeatEn == 1)?true:false);
		$("#HeartbeatCycle").val(sipCfg.heartBeatCycle);
		$("#HangingReminderToneTimer").val(sipCfg.rohT);
		$("#BusyToneTimer").val(sipCfg.busyT);
		$("#NoAnswerTimer").val(sipCfg.RingT);
		$("#flash_hook_time").val(sipCfg.flashhooktime);
		$("#flash_hook_time_min").val(sipCfg.flashhooktime_min);
		$("#RegisterRetryInterval").val(sipCfg.RegisterRetryInterval);
		$("#proxy0_sessionExpiry").val(sipCfg.sessionExpiry);
		$("#off_hook_alarm").val(sipCfg.off_hook_alarm);	
		$("#auto_dial").val(sipCfg.auto_dial);	
		$("#InterDigitTimerLong").val(sipCfg.InterDigitTimerLong);	
		$("#minSessionExpiry").val(sipCfg.minSessionExpiry);	
		$("#sip_en_heartbeat").prop("checked", (sipCfg.heartbeat == 1)?true:false);
		$("#PBXPrefix").val(sipCfg.PBXPrefix);	
		$("#digitmap_special").val(sipCfg.digitmap_special);
		$("#proxy0_reg_expire").val(sipCfg.proxy0_reg_expire);
		$("#heartbeat_type").val(sipCfg.heartbeat_type);
		$("#sip_encryption").val(sipCfg.sip_encryption);
		$("#rtp_encryption").val(sipCfg.rtp_encryption);
	
		if(sipCfg.users[0].pwd)
		{
			$("#port1_password").val("******");
		}
		else
		{
			$("#port1_password").val("");	
		}
		//if(voipGlobalCfg.MaxLineNum > 1)
		{
			var i = 1 ;
			for(i ; i <= voipGlobalCfg.MaxLineNum; i++ )
			{
				$("#port"+i+"_number").val(sipCfg.users[i-1].aor);
				$("#port"+i+"_login_id").val(sipCfg.users[i-1].use);
				$("#voip_enable_pots"+i).attr("checked", (1 == sipCfg.users[i-1].en) ? true : false);
				if(sipCfg.users[i-1].pwd)
				{
					$("#port"+i+"_password").val("******");
				}
					else
				{
					$("#port"+i+"_password").val("");
				}
				$("#en_call_waiting"+i).prop("checked", (sipCfg.users[i-1].callWait == 1)?true:false);
				//$("#voip_en_callid"+i).attr("disabled", true);
				//$("#sip_hotline_delay"+i).attr("disabled", true);
				$("#en_call_3way"+i).prop("checked", (sipCfg.users[i-1].call3way == 1)?true:false);
				$("#hotline_number"+i).val(sipCfg.users[i-1].hotlinenumber);
			}
		}
		proxyEnableChange();
		obProxyEnChan();
		registerEnChan();
		secproxyEnChan();
		secoutproxyEnChan();
		secregisterEnChan();
		heartBeatEnChan();	
		dialplanEnChan();
		specialdialplanEnChan();
		PBXPrefixEnChan();
		sessionEnableEnChan();
		//$("#voip_en_callid1").attr("disabled", true);
		//$("#sip_hotline_delay1").attr("disabled", true);
		$("#useUriPort").attr("disabled", true);
		$("#dial_plan_len").attr("disabled", true);
		$("#fastdial").attr("disabled", true);
}

