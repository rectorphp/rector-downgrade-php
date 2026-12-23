<?php

declare(strict_types=1);

use Rector\Config\RectorConfig;
use Rector\DowngradePhp72\Rector\FuncCall\DowngradeStreamIsattyRector;
use Rector\DowngradePhp74\Rector\ArrowFunction\ArrowFunctionToAnonymousFunctionRector;
use Rector\DowngradePhp81\Rector\FuncCall\DowngradeArrayIsListRector;
use Rector\DowngradePhp83\Rector\FuncCall\DowngradeJsonValidateRector;

return static function (RectorConfig $rectorConfig): void {
    $rectorConfig->rules([
        DowngradeArrayIsListRector::class,
        DowngradeJsonValidateRector::class,
        DowngradeStreamIsattyRector::class,
        ArrowFunctionToAnonymousFunctionRector::class,
    ]);
};
