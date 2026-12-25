<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

class SkipSideEffectBeforeCall
{
    public function run($key)
    {
        $this->save($this->first(), $this->resolveId() ?? throw new \RuntimeException());
        $items = [$this->first(), $this->resolveId() ?? throw new \RuntimeException()];
        $this->items[$this->first()] = $this->resolveId() ?? throw new \RuntimeException();
        $this->first()->save($this->resolveId() ?? throw new \RuntimeException());
        $items = [$key++, $this->resolveId() ?? throw new \RuntimeException()];
    }
}

?>
