var __GLOBAL__ = {
 pageRoot: ''
};
function generateNav() {
 var navs = {
  active: 0,
  items: [
   {
    name: '<% multilang(LANG_STATUS); %>',
    sub: 0
   },
   {
    name: '<% multilang(LANG_WIZARD); %>',
    sub: 1
   },
   {
    name: '<% multilang(LANG_LAN); %>',
    sub: 2
   },
   {
    name: '<% multilang(LANG_WAN); %>',
    sub: 4
   },
   {
    name: '<% multilang(LANG_SERVICES); %>',
    sub: 5
   },
   {
    name: '<% multilang(LANG_VOIP); %>',
    sub: 6
   },
   {
    name: '<% multilang(LANG_ADVANCE); %>',
    sub: 7
   },
   {
    name: '<% multilang(LANG_DIAGNOSTICS); %>',
    sub: 8
   },
   {
    name: '<% multilang(LANG_ADMIN); %>',
    sub: 9
   },
   {
    name: '<% multilang(LANG_STATISTICS); %>',
    sub: 10
   }
  ]
 };
 return navs;
}
function renderNav() {
 var nav = generateNav();
 var tpl = $('#nav-tmpl').html();
 var html = juicer(tpl, nav);
 $('#nav').html(html);
}
function generateSide() {
 var side = [];
 var sub0, sub1, sub2, sub3, sub4, sub5, sub6, sub7, sub8, sub9, sub10, sub11,sub12;
 var pageRoot = __GLOBAL__.pageRoot;
 sub0 = {
  key: 0,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_STATUS); %>',
    items: [
     {
      name: '<% multilang(LANG_DEVICE); %>',
      href: pageRoot + 'status.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IPV6); %>',
      href: pageRoot + 'status_ipv6.asp'
     }
     ,
     {
      name: '<% multilang(LANG_PON); %>',
      href: pageRoot + 'status_pon.asp'
     }
     ,
     {
      name: '<% multilang(LANG_VOIP); %>',
      href: pageRoot + 'voip_sip_status_new_web.asp'
     }
    ]
   }
  ]
 };
 sub1={
  key:1,
  active:'0-0',
  items:[
   {
    collapsed: false,
    name: '<% multilang(LANG_WIZARD); %>',
    items: [
     {
      name: '<% multilang(LANG_SETUP_WIZARD); %>',
      href: pageRoot + 'wizard_screen_menu.asp'
     }
    ]
   }
  ]
 };
 sub2={
  key:2,
  active:'0-0',
  items:[
   {
    collapsed: false,
    name: '<% multilang(LANG_LAN); %>',
    items: [
     {
      name: '<% multilang(LANG_LAN_INTERFACE_SETTINGS); %>',
      href: pageRoot + 'tcpiplan.asp'
     }
    ]
   }
  ]
 };
 sub4 = {
  key: 4,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_WAN); %>',
    items: [
     <% CheckMenuDisplay("wan_mode"); %>
     {
      name: '<% multilang(LANG_PON_WAN); %>',
      href: pageRoot + 'boaform/formWanRedirect?redirect-url=/multi_wan_generic.asp&if=pon'
     }
    ]
   }
  ]
 };
 sub5 = {
  key: 5,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_SERVICE); %>',
    items: [
     {
      name: '<% multilang(LANG_DHCP); %>',
      href: pageRoot + 'dhcpd.asp'
     }
     ,
     {
      name: '<% multilang(LANG_DYNAMIC_DNS); %>',
      href: pageRoot + 'ddns.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IGMP_PROXY); %>',
      href: pageRoot + 'igmproxy.asp'
     }
     ,
     {
      name: '<% multilang(LANG_UPNP); %>',
      href: pageRoot + 'upnp.asp'
     }
     ,
     {
      name: '<% multilang(LANG_RIP); %>',
      href: pageRoot + 'rip.asp'
     }
     ,
     {
      name: '<% multilang(LANG_DMS); %>',
      href: pageRoot + 'dms.asp'
     }
     ,
     {
      name: '<% multilang(LANG_SAMBA); %>',
      href: pageRoot + 'samba.asp'
     }
    ]
   },
   {
    collapsed: true,
    name: '<% multilang(LANG_FIREWALL); %>',
    items: [
     {
      name: '<% multilang(LANG_ALG); %>',
      href: pageRoot + 'algonoff.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IP_PORT_FILTERING); %>',
      href: pageRoot + 'fw-ipportfilter.asp'
     }
     ,
     {
      name: '<% multilang(LANG_MAC_FILTERING); %>',
      href: pageRoot + 'fw-macfilter.asp'
     }
     ,
     {
      name: '<% multilang(LANG_PORT_FORWARDING); %>',
      href: pageRoot + 'fw-portfw.asp'
     }
     ,
     {
      name: '<% multilang(LANG_URL_BLOCKING); %>',
      href: pageRoot + 'url_blocking.asp'
     }
     ,
     {
      name: '<% multilang(LANG_DOMAIN_BLOCKING); %>',
      href: pageRoot + 'domainblk.asp'
     }
     ,
     {
      name: '<% multilang(LANG_PARENTAL_CONTROL); %>',
      href: pageRoot + 'parental-ctrl.asp'
     }
     ,
     {
      name: '<% multilang(LANG_DMZ); %>',
      href: pageRoot + 'fw-dmz.asp'
     }
    ]
   }
  ]
 };
 sub6 = {
  key: 6,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_VOIP); %>',
    items: [
     {
      name: '<% multilang(LANG_PORT1); %>',
      href: pageRoot + 'voip_general_new_web.asp?port=0'
     }
     ,
     {
      name: '<% multilang(LANG_ADVANCE); %>',
      href: pageRoot + 'voip_advanced_new_web.asp'
     }
     ,
     {
      name: '<% multilang(LANG_TONE); %>',
      href: pageRoot + 'voip_tone_new_web.asp'
     }
     ,
     {
      name: '<% multilang(LANG_OTHER); %>',
      href: pageRoot + 'voip_other_new_web.asp'
     }
     ,
     {
      name: '<% multilang(LANG_NETWORK); %>',
      href: pageRoot + 'voip_network_new_web.asp'
     }
     ,
     {
      name: '<% multilang(LANG_VOIP_CALLHISTORY); %>',
      href: pageRoot + 'voip_callhistory_new_web.asp'
     }
     ,
     {
      name: '<% multilang(LANG_REGISTER_STATUS); %>',
      href: pageRoot + 'voip_sip_status_new_web.asp'
     }
    ]
   }
  ]
 };
 sub7 = {
  key: 7,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_ADVANCE); %>',
    items: [
     {
      name: '<% multilang(LANG_ARP_TABLE); %>',
      href: pageRoot + 'arptable.asp'
     }
     ,
     {
      name: '<% multilang(LANG_BRIDGING); %>',
      href: pageRoot + 'bridging.asp'
     }
     ,
     {
      name: '<% multilang(LANG_ROUTING); %>',
      href: pageRoot + 'routing.asp'
     }
     ,
     {
      name: '<% multilang(LANG_INTERFACE_GROUPING); %>',
      href: pageRoot + 'interface_grouping.asp'
     }
     ,
     {
      name: '<% multilang(LANG_OTHERS); %>',
      href: pageRoot + 'others.asp'
     }
    ]
   }
   ,
   {
    collapsed: true,
    name: '<% multilang(LANG_IP_QOS); %>',
    items: [
     {
      name: '<% multilang(LANG_QOS_POLICY); %>',
      href: pageRoot + 'net_qos_imq_policy.asp'
     },
     {
      name: '<% multilang(LANG_QOS_CLASSIFICATION); %>',
      href: pageRoot + 'net_qos_cls.asp'
     },
     {
      name: '<% multilang(LANG_TRAFFIC_SHAPING); %>',
      href: pageRoot + 'net_qos_traffictl.asp'
     }
    ]
   }
   ,
   {
    collapsed: true,
    name: '<% multilang(LANG_IPV6); %>',
    items: [
     {
      name: '<% multilang(LANG_IPV6); %> <% multilang(LANG_ENABLE); %>/<% multilang(LANG_DISABLE); %>',
      href: pageRoot + 'ipv6_enabledisable.asp'
     }
     ,
     {
      name: '<% multilang(LANG_RADVD); %>',
      href: pageRoot + 'radvdconf.asp'
     }
     ,
     {
      name: '<% multilang(LANG_DHCPV6); %>',
      href: pageRoot + 'dhcpdv6.asp'
     }
     ,
     {
      name: '<% multilang(LANG_MLD_PROXY); %>',
      href: pageRoot + 'app_mldProxy.asp'
     }
     ,
     {
      name: '<% multilang(LANG_MLD_SNOOPING); %>',
      href: pageRoot + 'app_mld_snooping.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IPV6_ROUTING); %>',
      href: pageRoot + 'routing_ipv6.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IP_PORT_FILTERING); %>',
      href: pageRoot + 'fw-ipportfilter-v6_IfId.asp'
     }
     ,
     {
      name: '<% multilang(LANG_IPV6_ACL); %>',
      href: pageRoot + 'aclv6.asp'
     }
    ]
   }
  ]
 };
 sub8 = {
  key: 8,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_DIAGNOSTICS); %>',
    items: [
     {
      name: '<% multilang(LANG_PING); %>',
      href: pageRoot + 'ping.asp'
     }
     ,
     {
                        name: '<% multilang(LANG_PING); %>6',
                        href: pageRoot + 'ping6.asp'
                    }
                    ,
                    {
                        name: '<% multilang(LANG_TRACERT); %>',
                        href: pageRoot + 'tracert.asp'
                    }
     ,
                    {
                        name: '<% multilang(LANG_TRACERT); %>6',
                        href: pageRoot + 'tracert6.asp'
                    }
    ]
   }
  ]
 };
 sub9 = {
  key: 9,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_ADMIN); %>',
    items: [
     <% CheckMenuDisplay("pon_settings"); %>
     <% CheckMenuDisplay("omci_info"); %>
     {
      name: '<% multilang(LANG_COMMIT_REBOOT); %>',
      href: pageRoot + 'reboot.asp'
     }
     ,
     {
      name: '<% multilang(LANG_MULTI_LINGUAL_SETTINGS); %>',
      href: pageRoot + 'multi_lang.asp'
     }
     ,
     {
      name: '<% multilang(LANG_BACKUP_RESTORE); %>',
      href: pageRoot + 'saveconf.asp'
     }
     ,
     {
      name: '<% multilang(LANG_SYSTEM_LOG); %>',
      href: pageRoot + 'syslog.asp'
     }
     ,
     {
      name: '<% multilang(LANG_PASSWORD); %>',
      href: pageRoot + 'password.asp'
     }
     ,
     {
      name: '<% multilang(LANG_FIRMWARE_UPGRADE); %>',
      href: pageRoot + 'upgrade.asp'
     }
     ,
     {
      name: '<% multilang(LANG_ACL); %>',
      href: pageRoot + 'acl.asp'
     }
     ,
     {
      name: '<% multilang(LANG_TIME_ZONE); %>',
      href: pageRoot + 'tz.asp'
     }
     ,
     {
      name: '<% multilang(LANG_TR_069); %>',
      href: pageRoot + 'tr069config.asp'
     }
    ]
   }
  ]
 };
 sub10 = {
  key: 10,
  active: '0-0',
  items: [
   {
    collapsed: false,
    name: '<% multilang(LANG_STATISTICS); %>',
    items: [
     {
      name: '<% multilang(LANG_INTERFACE); %>',
      href: pageRoot + 'stats.asp'
     }
     ,
     {
      name: '<% multilang(LANG_PON_STATISTICS); %>',
      href: pageRoot + '/admin/pon-stats.asp'
     }
    ]
   }
  ]
 };
 side.push(sub0);
 side.push(sub1);
 side.push(sub2);
 side.push(sub4);
 side.push(sub5);
 side.push(sub6);
 side.push(sub7);
 side.push(sub8);
 side.push(sub9);
 side.push(sub10);
 return side;
}
function adaptNav(side, key) {
    key = (key - 0)
        || 0;
    var sideObj = {};
    for (var i = 0; i < side.length; i++) {
        if (side[i] && side[i].key === key) {
            sideObj.active = side[i].active;
            sideObj.items = side[i].items;
            for (var j = 0; j < sideObj.items.length; j++) {
                sideObj.items[j].index = j;
            }
            return sideObj;
        }
    }
}
function renderSide(key) {
    var side = adaptNav(generateSide(), key);
    var tpl = $('#side-tmpl').html();
    var html = juicer(tpl, side);
    $('#side').html(html);
}
function setActive(items, current) {
    $(items).removeClass('active');
    $(current).addClass('active');
}
function setAccordion(item) {
    var $item = $(item);
    var className = 'collapsed';
    var $currentLi = $item.parents('li');
    var $allLi = $item.parents('#side').children('li');
    var $currentContent = $currentLi.children('ul');
    $allLi.addClass(className);
    $currentLi.removeClass(className);
}
