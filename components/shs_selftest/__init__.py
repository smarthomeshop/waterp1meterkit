"""One console reader for customer diagnostics and optional Improv Serial."""
import logging

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome.components import logger, uart
from esphome.const import CONF_ID
from esphome.core import CORE

DEPENDENCIES = ["logger"]
AUTO_LOAD = ["uart"]

ns = cg.esphome_ns.namespace("shs_selftest")
SelfTestConsole = ns.class_("SelfTestConsole", cg.Component, uart.UARTComponent)
CONFIG_SCHEMA = cv.Schema({
    cv.GenerateID(): cv.declare_id(SelfTestConsole),
    cv.Required("on_request"): automation.validate_automation(single=True),
}).extend(cv.COMPONENT_SCHEMA)


def console_available(config):
    log = config["logger"]
    unsupported = ("NONE", "ERROR", "WARN")
    test_level = log.get("logs", {}).get("shs_test", log.get("initial_level", log["level"]))
    return (
        log["baud_rate"] == 115200
        and log["hardware_uart"] == "UART0"
        and log["tx_buffer_size"] >= 768
        and log["level"] not in unsupported
        and test_level not in unsupported
        and "shs_test_serial" not in config
    )


async def to_code(config):
    if not console_available(CORE.config):
        logging.getLogger(__name__).warning(
            "USB self-test disabled: use the USB bridge on UART0 at 115200 baud with INFO "
            "or more detail, a TX buffer of at least 768 bytes, and no competing reader."
        )
        return
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    logger.request_console(384)
    if "improv_serial" in CORE.config:
        serial = CORE.config["improv_serial"]
        if "uart_id" not in serial:
            improv = await cg.get_variable(serial[CONF_ID])
            cg.add_define("USE_IMPROV_SERIAL_UART")
            cg.add(improv.set_uart(var))
            cg.add(var.set_forward_improv(True))
    await automation.build_automation(var.get_request_trigger(), [], config["on_request"])
