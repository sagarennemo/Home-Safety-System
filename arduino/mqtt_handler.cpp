#include "mqtt_handler.h"
#include "config.h"

void handleConfig(String payload) {

  Serial.println("Parsing config...");

  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, payload);

  if (error) {
    Serial.println("JSON parse failed");
    return;
  }

  maxTemp = doc["thresholds"]["maxTemp"] | 40;
  minTemp = doc["thresholds"]["minTemp"] | 10;
  maxHum  = doc["thresholds"]["maxHum"]  | 60;
  minHum  = doc["thresholds"]["minHum"]  | 10;
  maxNoise = doc["thresholds"]["maxNoise"] | 150;

  Serial.println("Updated thresholds:");
  Serial.println(maxTemp);
  Serial.println(minTemp);
  Serial.println(maxHum);
  Serial.println(minHum);
  Serial.println(maxNoise);
}

void onMessage(String &topic, String &payload) {

  Serial.println("=== MQTT MESSAGE RECEIVED ===");

  Serial.print("Topic: ");
  Serial.println(topic);

  Serial.print("Payload: ");
  Serial.println(payload);

  if (topic == TOPIC_CONFIG) {
    handleConfig(payload);
  }

  if (topic == "home/vue/commands") {

    systemArmed = (payload == "armed");

    mqttClient.publish(
      "home/wio/state",
      systemArmed ? "armed" : "disarmed"
    );
  }

  if (topic == "home/vue/motion") {

    motionEnabled = (payload == "on");

    mqttClient.publish(
      "home/wio/sensorstate/motion",
      motionEnabled ? "on" : "off"
    );
  }

  if (topic == "home/vue/sound") {

    loudnessEnabled = (payload == "on");

    mqttClient.publish(
      "home/wio/sensorstate/sound",
      loudnessEnabled ? "on" : "off"
    );
  }

  if (topic == "home/vue/flame") {

    flameEnabled = (payload == "on");

    mqttClient.publish(
      "home/wio/sensorstate/flame",
      flameEnabled ? "on" : "off"
    );
  }

  if (topic == "home/vue/temp_and_hum") {

    tempAndHumEnabled = (payload == "on");

    mqttClient.publish(
      "home/wio/sensorstate/temp_and_hum",
      tempAndHumEnabled ? "on" : "off"
    );
  }
}

void setupMQTT() {

  mqttClient.begin(
    "broker.hivemq.com",
    1883,
    net
  );

  mqttClient.onMessage(onMessage);

  mqttReconnect();
}

void mqttReconnect() {

  if (!mqttClient.connected()) {

    Serial.println("MQTT reconnecting...");

    if (mqttClient.connect("wio-client-123")) {

      Serial.println("MQTT connected!");

      bool subOK = mqttClient.subscribe(TOPIC_CONFIG);

      bool subVue = mqttClient.subscribe("home/vue/+");

      Serial.print("Subscribe result: ");

      Serial.println(subOK ? "SUCCESS" : "FAILED");

      Serial.println(subVue ? "SUCCESS" : "FAILED");

    } else {

      Serial.print("MQTT failed, error: ");

      Serial.println(mqttClient.lastError());
    }
  }
}